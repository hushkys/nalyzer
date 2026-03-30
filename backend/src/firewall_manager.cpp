#include "firewall_manager.h"
#include <winsock2.h>
#include <windows.h>
#include <netfw.h>
#include <comdef.h>
#include <comutil.h>

namespace _com_util {
    char* ConvertBSTRToString(BSTR pSrc) {
        if (!pSrc) return NULL;
        int len = WideCharToMultiByte(CP_ACP, 0, pSrc, -1, NULL, 0, NULL, NULL);
        char* str = new char[len];
        WideCharToMultiByte(CP_ACP, 0, pSrc, -1, str, len, NULL, NULL);
        return str;
    }
    BSTR ConvertStringToBSTR(const char* pSrc) {
        if (!pSrc) return NULL;
        int len = MultiByteToWideChar(CP_ACP, 0, pSrc, -1, NULL, 0);
        BSTR bstr = SysAllocStringLen(NULL, len - 1);
        MultiByteToWideChar(CP_ACP, 0, pSrc, -1, bstr, len);
        return bstr;
    }
}

static INetFwPolicy2* pNetFwPolicy2 = NULL;

bool FirewallManager::init() {
    HRESULT hr = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) return false;

    hr = CoCreateInstance(__uuidof(NetFwPolicy2), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwPolicy2), (void**)&pNetFwPolicy2);
    if (FAILED(hr)) {
        CoUninitialize();
        return false;
    }
    return true;
}

void FirewallManager::cleanup() {
    if (pNetFwPolicy2) {
        pNetFwPolicy2->Release();
        pNetFwPolicy2 = NULL;
    }
    CoUninitialize();
}

// Helper: case-insensitive string compare
static bool iequals(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    }
    return true;
}

std::vector<FirewallRule> FirewallManager::getRules() {
    std::vector<FirewallRule> activeRules;
    if (!pNetFwPolicy2) return activeRules;

    INetFwRules* pFwRules = NULL;
    HRESULT hr = pNetFwPolicy2->get_Rules(&pFwRules);
    if (FAILED(hr)) return activeRules;

    IUnknown* pEnumerator = NULL;
    hr = pFwRules->get__NewEnum(&pEnumerator);
    if (FAILED(hr)) {
        pFwRules->Release();
        return activeRules;
    }

    IEnumVARIANT* pVariant = NULL;
    hr = pEnumerator->QueryInterface(__uuidof(IEnumVARIANT), (void**)&pVariant);
    pEnumerator->Release();

    if (SUCCEEDED(hr)) {
        VARIANT var;
        VariantInit(&var);
        ULONG cFetched = 0;
        
        while (pVariant->Next(1, &var, &cFetched) == S_OK) {
            INetFwRule* pFwRule = NULL;
            var.punkVal->QueryInterface(__uuidof(INetFwRule), (void**)&pFwRule);
            
            if (pFwRule) {
                BSTR bstrName = NULL;
                BSTR bstrApp = NULL;
                NET_FW_ACTION action;
                NET_FW_RULE_DIRECTION dir;
                
                pFwRule->get_Name(&bstrName);
                pFwRule->get_ApplicationName(&bstrApp);
                pFwRule->get_Action(&action);
                pFwRule->get_Direction(&dir);

                if (bstrName && bstrApp) {
                    _bstr_t bName(bstrName, true);
                    std::string nameStr((const char*)bName);
                    
                    // ONLY return rules created by Nalyzer+
                    if (nameStr.find("Nalyzer+ Block") == 0) {
                        _bstr_t bApp(bstrApp, true);
                        std::string act = (action == NET_FW_ACTION_BLOCK) ? "Block" : "Allow";
                        std::string directionStr = (dir == NET_FW_RULE_DIR_IN) ? "IN" : "OUT";
                        
                        activeRules.push_back({ nameStr, act, (const char*)bApp, directionStr });
                    }
                }
                
                if (bstrName) SysFreeString(bstrName);
                if (bstrApp) SysFreeString(bstrApp);
                
                pFwRule->Release();
            }
            VariantClear(&var);
        }
        pVariant->Release();
    }
    pFwRules->Release();
    return activeRules;
}

bool FirewallManager::blockApplication(const std::string& appPath, int direction) {
    if (!pNetFwPolicy2) return false;

    INetFwRules* pFwRules = NULL;
    HRESULT hr = pNetFwPolicy2->get_Rules(&pFwRules);
    if (FAILED(hr)) return false;

    auto CreateRule = [&](NET_FW_RULE_DIRECTION dir, const std::string& suffix) {
        std::string ruleName = "Nalyzer+ Block " + suffix + ": " + appPath;
        _bstr_t bstrName(ruleName.c_str());
        
        pFwRules->Remove(bstrName);

        INetFwRule* pFwRule = NULL;
        if (SUCCEEDED(CoCreateInstance(__uuidof(NetFwRule), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwRule), (void**)&pFwRule))) {
            pFwRule->put_Name(bstrName);
            pFwRule->put_Direction(dir);
            pFwRule->put_Action(NET_FW_ACTION_BLOCK);
            _bstr_t bstrApp(appPath.c_str());
            pFwRule->put_ApplicationName(bstrApp);
            pFwRule->put_Enabled(VARIANT_TRUE);
            pFwRules->Add(pFwRule);
            pFwRule->Release();
        }
    };

    if (direction == 0)      CreateRule(NET_FW_RULE_DIR_IN, "IN");
    else if (direction == 1) CreateRule(NET_FW_RULE_DIR_OUT, "OUT");
    else if (direction == 2) {
        CreateRule(NET_FW_RULE_DIR_IN, "IN");
        CreateRule(NET_FW_RULE_DIR_OUT, "OUT");
    }

    pFwRules->Release();
    return true;
}

bool FirewallManager::unblockApplication(const std::string& appPath) {
    if (!pNetFwPolicy2) return false;

    INetFwRules* pFwRules = NULL;
    HRESULT hr = pNetFwPolicy2->get_Rules(&pFwRules);
    if (FAILED(hr)) return false;

    // Enumerate ALL rules and delete any Nalyzer+ rule matching this appPath
    // This handles old naming, new naming, case differences, etc.
    IUnknown* pEnumerator = NULL;
    hr = pFwRules->get__NewEnum(&pEnumerator);
    if (FAILED(hr)) { pFwRules->Release(); return false; }

    IEnumVARIANT* pVariant = NULL;
    hr = pEnumerator->QueryInterface(__uuidof(IEnumVARIANT), (void**)&pVariant);
    pEnumerator->Release();
    if (FAILED(hr)) { pFwRules->Release(); return false; }

    // Collect rule names to delete (can't modify collection while iterating)
    std::vector<std::string> toDelete;

    VARIANT var;
    VariantInit(&var);
    ULONG cFetched = 0;
    while (pVariant->Next(1, &var, &cFetched) == S_OK) {
        INetFwRule* pFwRule = NULL;
        var.punkVal->QueryInterface(__uuidof(INetFwRule), (void**)&pFwRule);
        if (pFwRule) {
            BSTR bstrName = NULL;
            BSTR bstrApp = NULL;
            pFwRule->get_Name(&bstrName);
            pFwRule->get_ApplicationName(&bstrApp);

            if (bstrName && bstrApp) {
                _bstr_t bName(bstrName, true);
                _bstr_t bApp(bstrApp, true);
                std::string nameStr((const char*)bName);
                std::string appStr((const char*)bApp);

                // Match if it's a Nalyzer+ rule AND the appPath matches (case-insensitive)
                if (nameStr.find("Nalyzer+ Block") == 0 && iequals(appStr, appPath)) {
                    toDelete.push_back(nameStr);
                }
            }
            if (bstrName) SysFreeString(bstrName);
            if (bstrApp) SysFreeString(bstrApp);
            pFwRule->Release();
        }
        VariantClear(&var);
    }
    pVariant->Release();

    // Now delete all matched rules
    for (const auto& name : toDelete) {
        _bstr_t bstrName(name.c_str());
        pFwRules->Remove(bstrName);
    }

    pFwRules->Release();
    return !toDelete.empty();
}

bool FirewallManager::blockIP(const std::string& ip, const std::string& label) {
    if (!pNetFwPolicy2) return false;

    INetFwRules* pFwRules = NULL;
    HRESULT hr = pNetFwPolicy2->get_Rules(&pFwRules);
    if (FAILED(hr)) return false;

    std::string ruleName = "Nalyzer+ ThreatBlock: " + label + " (" + ip + ")";
    _bstr_t bstrName(ruleName.c_str());

    // Remove if exists
    pFwRules->Remove(bstrName);

    INetFwRule* pFwRule = NULL;
    hr = CoCreateInstance(__uuidof(NetFwRule), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwRule), (void**)&pFwRule);
    if (FAILED(hr)) { pFwRules->Release(); return false; }

    pFwRule->put_Name(bstrName);
    pFwRule->put_Direction(NET_FW_RULE_DIR_OUT);
    pFwRule->put_Action(NET_FW_ACTION_BLOCK);
    
    _bstr_t bstrIP(ip.c_str());
    pFwRule->put_RemoteAddresses(bstrIP);
    pFwRule->put_Enabled(VARIANT_TRUE);
    
    _bstr_t bstrDesc("Blocked by Nalyzer+ Dynamic Threat Intelligence");
    pFwRule->put_Description(bstrDesc);

    hr = pFwRules->Add(pFwRule);
    pFwRule->Release();

    // Also block inbound from this IP
    INetFwRule* pFwRuleIn = NULL;
    if (SUCCEEDED(CoCreateInstance(__uuidof(NetFwRule), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwRule), (void**)&pFwRuleIn))) {
        std::string ruleNameIn = "Nalyzer+ ThreatBlock IN: " + label + " (" + ip + ")";
        _bstr_t bstrNameIn(ruleNameIn.c_str());
        pFwRuleIn->put_Name(bstrNameIn);
        pFwRuleIn->put_Direction(NET_FW_RULE_DIR_IN);
        pFwRuleIn->put_Action(NET_FW_ACTION_BLOCK);
        pFwRuleIn->put_RemoteAddresses(bstrIP);
        pFwRuleIn->put_Enabled(VARIANT_TRUE);
        pFwRuleIn->put_Description(bstrDesc);
        pFwRules->Add(pFwRuleIn);
        pFwRuleIn->Release();
    }

    pFwRules->Release();
    return SUCCEEDED(hr);
}

bool FirewallManager::unblockIP(const std::string& ip, const std::string& label) {
    if (!pNetFwPolicy2) return false;

    INetFwRules* pFwRules = NULL;
    HRESULT hr = pNetFwPolicy2->get_Rules(&pFwRules);
    if (FAILED(hr)) return false;

    std::string ruleOut = "Nalyzer+ ThreatBlock: " + label + " (" + ip + ")";
    std::string ruleIn = "Nalyzer+ ThreatBlock IN: " + label + " (" + ip + ")";
    
    _bstr_t bOut(ruleOut.c_str());
    _bstr_t bIn(ruleIn.c_str());
    pFwRules->Remove(bOut);
    pFwRules->Remove(bIn);

    pFwRules->Release();
    return true;
}
