#include "xdr_engine_enhanced.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <regex>
#include <chrono>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <queue>
#include <condition_variable>
#include <nlohmann/json.hpp>
#include <pcap.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <curl/curl.h>

using json = nlohmann::json;

XDREngineEnhanced::XDREngineEnhanced() 
    : m_running(false)
    , m_correlation_enabled(true)
    , m_automation_level(AutomationLevel::SEMI_AUTOMATIC)
    , m_ml_enabled(true)
    , m_threat_intelligence_enabled(true)
    , m_events_processed(0)
    , m_incidents_created(0)
    , m_threats_detected(0)
    , m_false_positives(0)
    , m_response_actions_executed(0)
    , m_threat_score_threshold(0.7f)
    , m_correlation_window_minutes(60)
    , m_max_events_in_memory(100000)
    , m_start_time(std::chrono::steady_clock::now()) {
    
    initialize_threat_intelligence_feeds();
    initialize_ml_models();
    initialize_correlation_rules();
    initialize_response_playbooks();
    initialize_threat_hunting_queries();
}

XDREngineEnhanced::~XDREngineEnhanced() {
    stop();
}

bool XDREngineEnhanced::initialize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_running) return true;
    
    m_running = true;
    
    // Start worker threads
    m_correlation_thread = std::thread(&XDREngineEnhanced::correlation_worker, this);
    m_ml_thread = std::thread(&XDREngineEnhanced::ml_worker, this);
    m_threat_intel_thread = std::thread(&XDREngineEnhanced::threat_intel_worker, this);
    m_hunting_thread = std::thread(&XDREngineEnhanced::threat_hunting_worker, this);
    m_cleanup_thread = std::thread(&XDREngineEnhanced::cleanup_worker, this);
    
    log_event("INFO", "XDR Engine Enhanced initialized");
    return true;
}

bool XDREngineEnhanced::stop() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_running) return true;
    
    m_running = false;
    m_cv.notify_all();
    
    if (m_correlation_thread.joinable()) m_correlation_thread.join();
    if (m_ml_thread.joinable()) m_ml_thread.join();
    if (m_threat_intel_thread.joinable()) m_threat_intel_thread.join();
    if (m_hunting_thread.joinable()) m_hunting_thread.join();
    if (m_cleanup_thread.joinable()) m_cleanup_thread.join();
    
    log_event("INFO", "XDR Engine Enhanced stopped");
    return true;
}

void XDREngineEnhanced::process_security_event(const SecurityEvent& event) {
    std::lock_guard<std::mutex> lock(m_event_mutex);
    
    SecurityEvent processed_event = event;
    processed_event.event_id = generate_event_id();
    processed_event.timestamp = std::chrono::system_clock::now();
    processed_event.processed = false;
    
    // Enrich with threat intelligence
    if (m_threat_intelligence_enabled) {
        enrich_with_threat_intel(processed_event);
    }
    
    // Calculate threat score using ML
    if (m_ml_enabled) {
        processed_event.threat_score = calculate_threat_score_ml(processed_event);
    }
    
    m_events.push_back(processed_event);
    m_events_processed++;
    
    // Trigger real-time correlation
    if (m_correlation_enabled && processed_event.threat_score > m_threat_score_threshold) {
        m_event_queue.push(processed_event);
        m_cv.notify_one();
    }
    
    // Auto-create incident for critical events
    if (processed_event.severity >= 8 && processed_event.threat_score > 0.8f) {
        create_incident_from_event(processed_event);
    }
}

void XDREngineEnhanced::correlation_worker() {
    while (m_running) {
        std::unique_lock<std::mutex> lock(m_queue_mutex);
        m_cv.wait(lock, [this] { return !m_event_queue.empty() || !m_running; });
        
        while (!m_event_queue.empty()) {
            SecurityEvent event = m_event_queue.front();
            m_event_queue.pop();
            lock.unlock();
            
            // Perform event correlation
            auto correlated_events = correlate_events(event);
            
            if (!correlated_events.empty()) {
                // Check for complex threats
                auto threats = detect_complex_threats(correlated_events);
                
                for (const auto& threat : threats) {
                    if (threat.confidence > 0.8f) {
                        create_incident_from_correlation(threat);
                        
                        // Execute automated response if enabled
                        if (m_automation_level >= AutomationLevel::AUTOMATIC) {
                            execute_response_playbook(threat);
                        }
                    }
                }
            }
            
            lock.lock();
        }
    }
}

std::vector<SecurityEvent> XDREngineEnhanced::correlate_events(const SecurityEvent& event) {
    std::vector<SecurityEvent> correlated;
    std::lock_guard<std::mutex> lock(m_event_mutex);
    
    auto window_start = event.timestamp - std::chrono::minutes(m_correlation_window_minutes);
    
    for (const auto& e : m_events) {
        if (e.timestamp >= window_start && e.timestamp <= event.timestamp) {
            // Check correlation rules
            for (const auto& rule : m_correlation_rules) {
                if (matches_correlation_rule(event, e, rule)) {
                    correlated.push_back(e);
                    break;
                }
            }
        }
    }
    
    return correlated;
}

std::vector<ComplexThreat> XDREngineEnhanced::detect_complex_threats(const std::vector<SecurityEvent>& events) {
    std::vector<ComplexThreat> threats;
    
    // APT Detection
    if (detect_apt_pattern(events)) {
        ComplexThreat threat;
        threat.threat_id = generate_threat_id();
        threat.threat_type = "APT";
        threat.description = "Advanced Persistent Threat detected";
        threat.confidence = calculate_confidence(events, "APT");
        threat.severity = 9;
        threat.affected_assets = extract_affected_assets(events);
        threat.mitre_tactics = {"Initial Access", "Persistence", "Command and Control"};
        threat.events = events;
        threats.push_back(threat);
    }
    
    // Lateral Movement Detection
    if (detect_lateral_movement(events)) {
        ComplexThreat threat;
        threat.threat_id = generate_threat_id();
        threat.threat_type = "LATERAL_MOVEMENT";
        threat.description = "Lateral movement detected across network";
        threat.confidence = calculate_confidence(events, "LATERAL");
        threat.severity = 8;
        threat.affected_assets = extract_affected_assets(events);
        threat.mitre_tactics = {"Lateral Movement", "Discovery"};
        threat.events = events;
        threats.push_back(threat);
    }
    
    // Data Exfiltration Detection
    if (detect_data_exfiltration(events)) {
        ComplexThreat threat;
        threat.threat_id = generate_threat_id();
        threat.threat_type = "DATA_EXFILTRATION";
        threat.description = "Potential data exfiltration detected";
        threat.confidence = calculate_confidence(events, "EXFIL");
        threat.severity = 9;
        threat.affected_assets = extract_affected_assets(events);
        threat.mitre_tactics = {"Exfiltration", "Collection"};
        threat.events = events;
        threats.push_back(threat);
    }
    
    return threats;
}

uint64_t XDREngineEnhanced::create_incident(const Incident& incident) {
    std::lock_guard<std::mutex> lock(m_incident_mutex);
    
    Incident new_incident = incident;
    new_incident.incident_id = generate_incident_id();
    new_incident.created = std::chrono::system_clock::now();
    new_incident.updated = new_incident.created;
    new_incident.status = IncidentStatus::OPEN;
    new_incident.assigned_to = "";
    
    // Auto-assign based on severity and type
    new_incident.assigned_to = auto_assign_incident(new_incident);
    
    m_incidents.push_back(new_incident);
    m_incidents_created++;
    
    // Generate alert
    generate_alert(new_incident);
    
    return new_incident.incident_id;
}

void XDREngineEnhanced::execute_response_playbook(const ComplexThreat& threat) {
    // Find matching playbook
    for (const auto& playbook : m_response_playbooks) {
        if (playbook.trigger_threat_types.count(threat.threat_type) > 0) {
            execute_playbook_steps(playbook, threat);
            m_response_actions_executed++;
            break;
        }
    }
}

void XDREngineEnhanced::execute_playbook_steps(const ResponsePlaybook& playbook, const ComplexThreat& threat) {
    for (const auto& step : playbook.steps) {
        if (!step.automatic && m_automation_level < AutomationLevel::FULL_AUTOMATIC) {
            continue; // Skip manual steps in automatic mode
        }
        
        bool success = false;
        
        switch (step.action) {
            case ResponseAction::BLOCK_IP:
                success = execute_block_ip(step.parameters.at("ip_address"));
                break;
            case ResponseAction::ISOLATE_HOST:
                success = execute_isolate_host(step.parameters.at("host_id"));
                break;
            case ResponseAction::DISABLE_USER:
                success = execute_disable_user(step.parameters.at("username"));
                break;
            case ResponseAction::KILL_PROCESS:
                success = execute_kill_process(step.parameters.at("process_id"));
                break;
            case ResponseAction::COLLECT_EVIDENCE:
                success = execute_collect_evidence(threat);
                break;
            case ResponseAction::NOTIFY_ADMIN:
                success = execute_notify_admin(threat, step.parameters.at("message"));
                break;
            case ResponseAction::CREATE_TICKET:
                success = execute_create_ticket(threat);
                break;
            case ResponseAction::RUN_SCAN:
                success = execute_run_scan(step.parameters.at("target"), step.parameters.at("scan_type"));
                break;
            case ResponseAction::UPDATE_FIREWALL:
                success = execute_update_firewall(step.parameters);
                break;
        }
        
        if (!success && step.stop_on_failure) {
            log_event("ERROR", "Playbook step failed, stopping execution: " + step.name);
            break;
        }
    }
}

// Threat Intelligence Integration
void XDREngineEnhanced::update_threat_intelligence() {
    for (const auto& feed : m_threat_intel_feeds) {
        if (feed.enabled) {
            download_threat_feed(feed);
        }
    }
}

void XDREngineEnhanced::download_threat_feed(const ThreatIntelligenceFeed& feed) {
    CURL* curl = curl_easy_init();
    if (!curl) return;
    
    std::string response_data;
    curl_easy_setopt(curl, CURLOPT_URL, feed.url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
    
    if (!feed.api_key.empty()) {
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, ("Authorization: " + feed.api_key).c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }
    
    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    
    if (res == CURLE_OK) {
        parse_threat_feed(feed.name, response_data);
    }
}

size_t XDREngineEnhanced::write_callback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void XDREngineEnhanced::parse_threat_feed(const std::string& feed_name, const std::string& data) {
    try {
        json j = json::parse(data);
        
        std::lock_guard<std::mutex> lock(m_ioc_mutex);
        
        for (const auto& item : j) {
            ThreatIndicator ioc;
            ioc.type = item.value("type", "unknown");
            ioc.value = item.value("indicator", "");
            ioc.confidence = item.value("confidence", 50);
            ioc.severity = item.value("severity", 5);
            ioc.first_seen = std::chrono::system_clock::now();
            ioc.last_seen = ioc.first_seen;
            ioc.source = feed_name;
            ioc.mitre_techniques = item.value("mitre_techniques", std::vector<std::string>{});
            
            if (!ioc.value.empty()) {
                m_threat_indicators[ioc.value] = ioc;
            }
        }
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to parse threat feed: " + std::string(e.what()));
    }
}

void XDREngineEnhanced::enrich_with_threat_intel(SecurityEvent& event) {
    std::shared_lock<std::shared_mutex> lock(m_ioc_mutex);
    
    // Check IP against threat indicators
    if (m_threat_indicators.count(event.source_ip) > 0) {
        const auto& ioc = m_threat_indicators[event.source_ip];
        event.threat_intel.push_back(json{"IP_MATCH", ioc.type, ioc.confidence});
        event.threat_score += ioc.confidence / 100.0f;
    }
    
    // Check domain
    if (!event.domain.empty() && m_threat_indicators.count(event.domain) > 0) {
        const auto& ioc = m_threat_indicators[event.domain];
        event.threat_intel.push_back(json{"DOMAIN_MATCH", ioc.type, ioc.confidence});
        event.threat_score += ioc.confidence / 100.0f;
    }
    
    // Check hash
    if (!event.file_hash.empty() && m_threat_indicators.count(event.file_hash) > 0) {
        const auto& ioc = m_threat_indicators[event.file_hash];
        event.threat_intel.push_back(json{"HASH_MATCH", ioc.type, ioc.confidence});
        event.threat_score += ioc.confidence / 100.0f;
    }
}

// Machine Learning
float XDREngineEnhanced::calculate_threat_score_ml(const SecurityEvent& event) {
    // Feature extraction
    std::vector<float> features;
    
    // Temporal features
    auto hour = std::chrono::system_clock::to_time_t(event.timestamp) / 3600 % 24;
    features.push_back(static_cast<float>(hour) / 24.0f); // Time of day
    
    // Event type encoding
    features.push_back(static_cast<float>(static_cast<int>(event.event_type)) / 10.0f);
    
    // Severity
    features.push_back(static_cast<float>(event.severity) / 10.0f);
    
    // Frequency features (events from same source in last hour)
    features.push_back(calculate_source_frequency(event.source_ip));
    
    // Behavioral features
    features.push_back(event.user_risk_score);
    features.push_back(event.asset_criticality);
    
    // Apply ML model (simplified - in production use TensorFlow/PyTorch)
    float score = apply_ml_model(features);
    
    // Normalize to 0-1
    return std::min(1.0f, std::max(0.0f, score));
}

float XDREngineEnhanced::apply_ml_model(const std::vector<float>& features) {
    // Simplified ML inference - weighted sum with learned weights
    // In production, this would use a trained neural network
    
    std::vector<float> weights = {0.15f, 0.1f, 0.2f, 0.25f, 0.15f, 0.15f};
    
    float score = 0.0f;
    for (size_t i = 0; i < features.size() && i < weights.size(); ++i) {
        score += features[i] * weights[i];
    }
    
    // Add bias
    score += 0.1f;
    
    return score;
}

float XDREngineEnhanced::calculate_source_frequency(const std::string& source_ip) {
    std::lock_guard<std::mutex> lock(m_event_mutex);
    
    auto one_hour_ago = std::chrono::system_clock::now() - std::chrono::hours(1);
    int count = 0;
    
    for (const auto& e : m_events) {
        if (e.source_ip == source_ip && e.timestamp > one_hour_ago) {
            count++;
        }
    }
    
    // Normalize
    return std::min(1.0f, static_cast<float>(count) / 100.0f);
}

// Threat Detection Patterns
bool XDREngineEnhanced::detect_apt_pattern(const std::vector<SecurityEvent>& events) {
    // APT indicators:
    // 1. Long dwell time
    // 2. Multiple reconnaissance events
    // 3. Lateral movement
    // 4. Data staging
    
    if (events.size() < 10) return false;
    
    auto time_range = events.back().timestamp - events.front().timestamp;
    if (time_range < std::chrono::hours(24)) return false; // APTs have long dwell time
    
    int recon_count = 0;
    int lateral_count = 0;
    int staging_count = 0;
    
    for (const auto& e : events) {
        if (e.event_type == SecurityEventType::RECONNAISSANCE) recon_count++;
        if (e.event_type == SecurityEventType::LATERAL_MOVEMENT) lateral_count++;
        if (e.event_type == SecurityEventType::DATA_ACCESS) staging_count++;
    }
    
    return recon_count >= 5 && lateral_count >= 3 && staging_count >= 2;
}

bool XDREngineEnhanced::detect_lateral_movement(const std::vector<SecurityEvent>& events) {
    // Lateral movement indicators:
    // 1. Authentication events to multiple hosts
    // 2. Network connections between internal hosts
    // 3. Credential usage across systems
    
    std::set<std::string> target_hosts;
    std::set<std::string> source_hosts;
    
    for (const auto& e : events) {
        if (e.event_type == SecurityEventType::AUTHENTICATION ||
            e.event_type == SecurityEventType::NETWORK_CONNECTION) {
            target_hosts.insert(e.target_host);
            source_hosts.insert(e.source_host);
        }
    }
    
    return target_hosts.size() >= 3 && source_hosts.size() >= 2;
}

bool XDREngineEnhanced::detect_data_exfiltration(const std::vector<SecurityEvent>& events) {
    // Data exfiltration indicators:
    // 1. Large data transfers
    // 2. Unusual outbound connections
    // 3. Compressed/archive activity followed by transfer
    
    int large_transfer_count = 0;
    int suspicious_outbound = 0;
    
    for (const auto& e : events) {
        if (e.event_type == SecurityEventType::DATA_TRANSFER && e.data_size > 100000000) {
            large_transfer_count++;
        }
        if (e.event_type == SecurityEventType::NETWORK_CONNECTION && e.is_outbound) {
            suspicious_outbound++;
        }
    }
    
    return large_transfer_count >= 3 || suspicious_outbound >= 10;
}

// Initialization
void XDREngineEnhanced::initialize_threat_intelligence_feeds() {
    // Open Source Threat Intelligence Feeds
    m_threat_intel_feeds.push_back(json{
        "AlienVault OTX",
        "https://otx.alienvault.com/api/v1/pulses/subscribed",
        "",
        3600, // Update every hour
        true
    });
    
    m_threat_intel_feeds.push_back(json{
        "Abuse.ch URLhaus",
        "https://urlhaus-api.abuse.ch/downloads/csv_recent/",
        "",
        1800, // Update every 30 minutes
        true
    });
    
    m_threat_intel_feeds.push_back(json{
        "EmergingThreats",
        "https://rules.emergingthreats.net/open/suricata/rules/emerging-all.rules",
        "",
        3600,
        true
    });
}

void XDREngineEnhanced::initialize_ml_models() {
    // In production, load pre-trained models from disk
    // For now, use simplified rule-based approach
    log_event("INFO", "ML models initialized (simplified mode)");
}

void XDREngineEnhanced::initialize_correlation_rules() {
    // APT Detection Rule
    CorrelationRule apt_rule;
    apt_rule.rule_id = generate_rule_id();
    apt_rule.name = "APT Pattern Detection";
    apt_rule.description = "Detects advanced persistent threat patterns";
    apt_rule.condition = "recon_count > 5 AND lateral_count > 3";
    apt_rule.severity_threshold = 7;
    apt_rule.time_window = std::chrono::hours(24);
    m_correlation_rules.push_back(apt_rule);
    
    // Brute Force Detection
    CorrelationRule brute_rule;
    brute_rule.rule_id = generate_rule_id();
    brute_rule.name = "Brute Force Attack";
    brute_rule.description = "Multiple failed authentication attempts";
    brute_rule.condition = "failed_auth_count > 10 in 5 minutes";
    brute_rule.severity_threshold = 6;
    brute_rule.time_window = std::chrono::minutes(5);
    m_correlation_rules.push_back(brute_rule);
    
    // Data Exfiltration
    CorrelationRule exfil_rule;
    exfil_rule.rule_id = generate_rule_id();
    exfil_rule.name = "Data Exfiltration";
    exfil_rule.description = "Suspicious data transfer patterns";
    exfil_rule.condition = "large_transfer AND unusual_destination";
    exfil_rule.severity_threshold = 8;
    exfil_rule.time_window = std::chrono::hours(1);
    m_correlation_rules.push_back(exfil_rule);
}

void XDREngineEnhanced::initialize_response_playbooks() {
    // Malware Response Playbook
    ResponsePlaybook malware_pb;
    malware_pb.playbook_id = generate_playbook_id();
    malware_pb.name = "Malware Response";
    malware_pb.description = "Automated response to malware detection";
    malware_pb.trigger_threat_types = {"MALWARE", "RANSOMWARE", "TROJAN"};
    
    PlaybookStep step1;
    step1.name = "Isolate Host";
    step1.action = ResponseAction::ISOLATE_HOST;
    step1.parameters = {{"host_id", "{{affected_host}}"}};
    step1.automatic = true;
    step1.stop_on_failure = false;
    malware_pb.steps.push_back(step1);
    
    PlaybookStep step2;
    step2.name = "Collect Evidence";
    step2.action = ResponseAction::COLLECT_EVIDENCE;
    step2.automatic = true;
    step2.stop_on_failure = false;
    malware_pb.steps.push_back(step2);
    
    PlaybookStep step3;
    step3.name = "Notify Admin";
    step3.action = ResponseAction::NOTIFY_ADMIN;
    step3.parameters = {{"message", "Malware detected on host {{affected_host}}"}};
    step3.automatic = false;
    step3.stop_on_failure = false;
    malware_pb.steps.push_back(step3);
    
    m_response_playbooks.push_back(malware_pb);
    
    // Data Exfiltration Playbook
    ResponsePlaybook exfil_pb;
    exfil_pb.playbook_id = generate_playbook_id();
    exfil_pb.name = "Data Exfiltration Response";
    exfil_pb.description = "Response to potential data exfiltration";
    exfil_pb.trigger_threat_types = {"DATA_EXFILTRATION"};
    
    PlaybookStep exfil_step1;
    exfil_step1.name = "Block Outbound";
    exfil_step1.action = ResponseAction::UPDATE_FIREWALL;
    exfil_step1.parameters = {{"action", "block_outbound"}, {"target", "{{destination_ip}}"}};
    exfil_step1.automatic = true;
    exfil_step1.stop_on_failure = true;
    exfil_pb.steps.push_back(exfil_step1);
    
    PlaybookStep exfil_step2;
    exfil_step2.name = "Disable User";
    exfil_step2.action = ResponseAction::DISABLE_USER;
    exfil_step2.parameters = {{"username", "{{user}}"}};
    exfil_step2.automatic = false;
    exfil_step2.stop_on_failure = false;
    exfil_pb.steps.push_back(exfil_step2);
    
    m_response_playbooks.push_back(exfil_pb);
}

void XDREngineEnhanced::initialize_threat_hunting_queries() {
    ThreatHuntQuery query1;
    query1.query_id = generate_query_id();
    query1.name = "Unusual Admin Activity";
    query1.description = "Detects unusual administrative account usage";
    query1.query_text = R"(
        SELECT * FROM security_events 
        WHERE event_type = 'PRIVILEGE_ESCALATION' 
        AND timestamp > NOW() - INTERVAL 24 HOUR
        GROUP BY user
        HAVING COUNT(*) > 5
    )";
    query1.mitre_techniques = {"T1078", "T1098"};
    m_threat_hunt_queries.push_back(query1);
    
    ThreatHuntQuery query2;
    query2.query_id = generate_query_id();
    query2.name = "PowerShell Obfuscation";
    query2.description = "Detects obfuscated PowerShell commands";
    query2.query_text = R"(
        SELECT * FROM process_events 
        WHERE process_name = 'powershell.exe' 
        AND (command_line LIKE '%-enc%' OR command_line LIKE '%-encoded%')
        AND timestamp > NOW() - INTERVAL 1 HOUR
    )";
    query2.mitre_techniques = {"T1059.001", "T1027"};
    m_threat_hunt_queries.push_back(query2);
}

// Utility Functions
void XDREngineEnhanced::log_event(const std::string& level, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    std::string timestamp = ss.str();
    
    std::cout << "[" << timestamp << "] [" << level << "] XDR: " << message << std::endl;
}

uint64_t XDREngineEnhanced::generate_event_id() {
    static std::atomic<uint64_t> counter{1};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

uint64_t XDREngineEnhanced::generate_incident_id() {
    static std::atomic<uint64_t> counter{1000};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

uint64_t XDREngineEnhanced::generate_threat_id() {
    static std::atomic<uint64_t> counter{5000};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

uint64_t XDREngineEnhanced::generate_rule_id() {
    static std::atomic<uint64_t> counter{100};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

uint64_t XDREngineEnhanced::generate_playbook_id() {
    static std::atomic<uint64_t> counter{200};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

uint64_t XDREngineEnhanced::generate_query_id() {
    static std::atomic<uint64_t> counter{300};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

std::string XDREngineEnhanced::auto_assign_incident(const Incident& incident) {
    // Simple round-robin assignment
    static std::atomic<int> counter{0};
    std::vector<std::string> analysts = {"analyst1", "analyst2", "analyst3"};
    
    if (incident.severity >= 9) {
        return "senior_analyst"; // Critical incidents go to senior
    }
    
    int idx = counter.fetch_add(1, std::memory_order_relaxed) % analysts.size();
    return analysts[idx];
}

void XDREngineEnhanced::generate_alert(const Incident& incident) {
    // In production, send to SIEM, email, Slack, etc.
    log_event("ALERT", "Incident " + std::to_string(incident.incident_id) + 
              " created: " + incident.title + " (Severity: " + std::to_string(incident.severity) + ")");
}

void XDREngineEnhanced::cleanup_worker() {
    while (m_running) {
        std::this_thread::sleep_for(std::chrono::minutes(10));
        
        std::lock_guard<std::mutex> lock(m_event_mutex);
        
        // Remove old events (older than 24 hours)
        auto cutoff = std::chrono::system_clock::now() - std::chrono::hours(24);
        
        auto it = std::remove_if(m_events.begin(), m_events.end(),
            [cutoff](const SecurityEvent& e) { return e.timestamp < cutoff; });
        
        m_events.erase(it, m_events.end());
        
        // Limit events in memory
        if (m_events.size() > m_max_events_in_memory) {
            m_events.erase(m_events.begin(), m_events.end() - m_max_events_in_memory);
        }
    }
}
