#include "rdp_handler.h"
#include <winsock2.h>
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <vector>

using namespace Gdiplus;

ULONG_PTR RDPHandler::gdiplusToken = 0;

bool RDPHandler::init() {
    GdiplusStartupInput gdiplusStartupInput;
    return GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL) == Ok;
}

void RDPHandler::cleanup() {
    if (gdiplusToken) GdiplusShutdown(gdiplusToken);
}

int RDPHandler::GetEncoderClsid(const WCHAR* format, CLSID* pClsid) {
    UINT num = 0, size = 0;
    GetImageEncodersSize(&num, &size);
    if (size == 0) return -1;
    ImageCodecInfo* pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
    if (pImageCodecInfo == NULL) return -1;
    GetImageEncoders(num, size, pImageCodecInfo);
    for (UINT j = 0; j < num; ++j) {
        if (wcscmp(pImageCodecInfo[j].MimeType, format) == 0) {
            *pClsid = pImageCodecInfo[j].Clsid;
            free(pImageCodecInfo);
            return j;
        }
    }
    free(pImageCodecInfo);
    return -1;
}

std::vector<unsigned char> RDPHandler::captureScreenSync() {
    int x1 = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int y1 = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    HDC hScreenDC = GetDC(NULL);
    HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, width, height);
    HGDIOBJ hOldObj = SelectObject(hMemoryDC, hBitmap);
    BitBlt(hMemoryDC, 0, 0, width, height, hScreenDC, x1, y1, SRCCOPY);

    std::vector<unsigned char> buffer;
    {
        Bitmap bitmap(hBitmap, NULL);
        CLSID clsid;
        GetEncoderClsid(L"image/jpeg", &clsid);

        IStream* pStream = NULL;
        if (CreateStreamOnHGlobal(NULL, TRUE, &pStream) == S_OK) {
            EncoderParameters encoderParameters;
            encoderParameters.Count = 1;
            encoderParameters.Parameter[0].Guid = EncoderQuality;
            encoderParameters.Parameter[0].Type = EncoderParameterValueTypeLong;
            encoderParameters.Parameter[0].NumberOfValues = 1;
            ULONG quality = 75; // Balanced quality/performance
            encoderParameters.Parameter[0].Value = &quality;

            if (bitmap.Save(pStream, &clsid, &encoderParameters) == Ok) {
                HGLOBAL hGlobal = NULL;
                if (GetHGlobalFromStream(pStream, &hGlobal) == S_OK) {
                    void* pData = GlobalLock(hGlobal);
                    if (pData) {
                        SIZE_T size = GlobalSize(hGlobal);
                        buffer.assign((unsigned char*)pData, (unsigned char*)pData + size);
                        GlobalUnlock(hGlobal);
                    }
                }
            }
            pStream->Release();
        }
    }

    SelectObject(hMemoryDC, hOldObj);
    DeleteObject(hBitmap);
    DeleteDC(hMemoryDC);
    ReleaseDC(NULL, hScreenDC);

    return buffer;
}
