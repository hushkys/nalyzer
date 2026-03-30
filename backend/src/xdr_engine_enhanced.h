#ifndef XDR_ENGINE_ENHANCED_H
#define XDR_ENGINE_ENHANCED_H

#include <windows.h>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <memory>
#include <unordered_map>
#include <regex>
#include <chrono>
#include <fstream>
#include <sstream>
#include <queue>
#include <condition_variable>
#include <wininet.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <winternl.h>
#include <iptypes.h>
#include <winhttp.h>
#include <shlwapi.h>
#include <json/json.h>

// XDR structures
struct ThreatIndicator {
    std::string id;
    std::string type;  // ip, domain, hash, url, email
    std::string value;
    std::string source;
    std::string description;
    int severity;     // 1-10
    std::chrono::system_clock::time_point first_seen;
    std::chrono::system_clock::time_point last_seen;
    uint64_t occurrence_count;
    std::vector<std::string> tags;
    std::map<std::string, std::string> attributes;
    bool is_active;
    double confidence_score;
};

struct SecurityEvent {
    std::string id;
    std::string title;
    std::string description;
    std::string category;
    int severity;
    std::chrono::system_clock::time_point timestamp;
    std::string source_system;
    std::string source_ip;
    std::string target_ip;
    std::string process_name;
    DWORD process_id;
    std::vector<ThreatIndicator> indicators;
    std::vector<std::string> affected_assets;
    std::map<std::string, std::string> event_data;
    bool is_confirmed;
    bool is_false_positive;
    std::string assigned_to;
    std::string status;  // new, investigating, resolved, false_positive
    std::chrono::system_clock::time_point resolved_time;
    std::string resolution_notes;
};

struct Incident {
    std::string id;
    std::string title;
    std::string description;
    std::string category;
    int severity;
    std::chrono::system_clock::time_point created;
    std::chrono::system_clock::time_point detected;
    std::chrono::system_clock::time_point resolved;
    std::string status;  // open, investigating, contained, eradicated, recovered, closed
    std::vector<SecurityEvent> related_events;
    std::vector<ThreatIndicator> indicators;
    std::vector<std::string> affected_assets;
    std::string assigned_to;
    std::string created_by;
    std::string resolved_by;
    std::string resolution_summary;
    std::map<std::string, std::string> incident_data;
    double risk_score;
    std::vector<std::string> mitigation_steps;
    std::vector<std::string> prevention_steps;
};

struct CorrelationRule {
    std::string id;
    std::string name;
    std::string description;
    std::vector<std::string> event_types;
    std::vector<std::string> conditions;
    std::string correlation_logic;
    int time_window;  // seconds
    int min_events;
    int max_events;
    std::string severity;
    std::string category;
    bool enabled;
    std::chrono::system_clock::time_point created;
    std::chrono::system_clock::time_point last_triggered;
    uint64_t trigger_count;
};

struct Playbook {
    std::string id;
    std::string name;
    std::string description;
    std::string category;
    std::vector<std::string> trigger_conditions;
    std::vector<PlaybookStep> steps;
    bool enabled;
    bool auto_execute;
    std::chrono::system_clock::time_point created;
    std::chrono::system_clock::time_point last_executed;
    uint64_t execution_count;
    double success_rate;
};

struct PlaybookStep {
    std::string id;
    std::string name;
    std::string description;
    std::string action_type;  // block_ip, quarantine_file, isolate_system, etc.
    std::map<std::string, std::string> parameters;
    std::string condition;    // when to execute this step
    int timeout;             // seconds
    bool is_critical;
    std::string on_failure;  // continue, abort, retry
    int retry_count;
    std::string success_criteria;
};

struct ThreatHuntQuery {
    std::string id;
    std::string name;
    std::string description;
    std::string query_language;  // KQL, SQL, SPL
    std::string query;
    std::vector<std::string> data_sources;
    std::chrono::seconds time_range;
    std::string schedule;  // cron-like
    bool enabled;
    std::chrono::system_clock::time_point created;
    std::chrono::system_clock::time_point last_run;
    std::vector<std::string> results;
    uint64_t result_count;
};

struct Asset {
    std::string id;
    std::string name;
    std::string type;  // workstation, server, mobile, network_device
    std::string ip_address;
    std::string mac_address;
    std::string os;
    std::string owner;
    std::string department;
    std::vector<std::string> software;
    std::vector<std::string> services;
    std::chrono::system_clock::time_point last_seen;
    bool is_online;
    double risk_score;
    std::vector<std::string> vulnerabilities;
    std::vector<std::string> open_ports;
    std::map<std::string, std::string> attributes;
};

enum class AutomationLevel {
    NONE,
    SEMI_AUTOMATIC,
    AUTOMATIC,
    FULLY_AUTOMATIC
};

enum class ResponseAction {
    BLOCK_IP,
    QUARANTINE_FILE,
    ISOLATE_SYSTEM,
    DISABLE_ACCOUNT,
    BLOCK_DOMAIN,
    UPDATE_SIGNATURES,
    SCAN_SYSTEM,
    COLLECT_EVIDENCE,
    NOTIFY_ADMIN,
    LOG_EVENT
};

class XDREngineEnhanced {
private:
    // Core components
    std::atomic<bool> m_running;
    std::thread m_correlation_thread;
    std::thread m_automation_thread;
    std::thread m_hunting_thread;
    std::thread m_response_thread;
    std::thread m_intelligence_thread;
    
    // Synchronization
    std::mutex m_events_mutex;
    std::mutex m_incidents_mutex;
    std::mutex m_indicators_mutex;
    std::mutex m_correlations_mutex;
    std::mutex m_playbooks_mutex;
    std::mutex m_hunting_mutex;
    std::mutex m_assets_mutex;
    std::condition_variable m_events_cv;
    
    // Data storage
    std::vector<SecurityEvent> m_security_events;
    std::vector<Incident> m_incidents;
    std::vector<ThreatIndicator> m_threat_indicators;
    std::vector<CorrelationRule> m_correlation_rules;
    std::vector<Playbook> m_playbooks;
    std::vector<ThreatHuntQuery> m_hunting_queries;
    std::vector<Asset> m_assets;
    
    // Event processing
    std::queue<SecurityEvent> m_event_queue;
    std::queue<Incident> m_incident_queue;
    std::queue<ThreatIndicator> m_indicator_queue;
    
    // Threat intelligence
    std::unordered_map<std::string, std::vector<ThreatIndicator>> m_ti_feeds;
    std::chrono::minutes m_ti_update_interval;
    std::unordered_map<std::string, std::chrono::system_clock::time_point> m_ti_cache;
    
    // Automation
    AutomationLevel m_automation_level;
    bool m_auto_correlation_enabled;
    bool m_auto_response_enabled;
    bool m_auto_hunting_enabled;
    bool m_auto_triage_enabled;
    
    // Performance tracking
    std::atomic<uint64_t> m_events_processed;
    std::atomic<uint64_t> m_incidents_created;
    std::atomic<uint64_t> m_correlations_found;
    std::atomic<uint64_t> m_automations_executed;
    std::atomic<uint64_t> m_hunts_completed;
    std::chrono::steady_clock::time_point m_start_time;
    
    // Integration
    std::unordered_map<std::string, std::string> m_integrations;
    std::unordered_map<std::string, std::string> m_api_keys;
    std::unordered_map<std::string, std::string> m_webhooks;
    
    // Analytics
    std::unordered_map<std::string, uint64_t> m_event_stats;
    std::unordered_map<std::string, uint64_t> m_incident_stats;
    std::unordered_map<std::string, uint64_t> m_threat_stats;
    std::unordered_map<std::string, double> m_risk_scores;
    
    // Configuration
    std::string m_database_path;
    std::string m_log_path;
    std::string m_config_path;
    int m_max_events;
    int m_max_incidents;
    int m_max_indicators;
    std::chrono::hours m_retention_period;
    
    // Response capabilities
    std::unordered_map<std::string, std::function<bool(const std::map<std::string, std::string>&)>> m_response_actions;
    
    // Machine learning
    std::vector<std::vector<double>> m_event_features;
    std::unordered_map<std::string, double> m_anomaly_scores;
    std::chrono::hours m_ml_training_interval;
    
    // Reporting
    std::ofstream m_report_file;
    bool m_reporting_enabled;
    std::queue<std::string> m_report_queue;
    
public:
    XDREngineEnhanced();
    ~XDREngineEnhanced();
    
    // Core engine control
    bool initialize();
    bool start();
    bool stop();
    bool is_running() const { return m_running.load(); }
    
    // Event management
    bool add_security_event(const SecurityEvent& event);
    bool update_security_event(const SecurityEvent& event);
    bool remove_security_event(const std::string& event_id);
    SecurityEvent get_security_event(const std::string& event_id);
    std::vector<SecurityEvent> get_security_events();
    std::vector<SecurityEvent> get_events_by_severity(int severity);
    std::vector<SecurityEvent> get_events_by_time_range(const std::chrono::system_clock::time_point& start,
                                                        const std::chrono::system_clock::time_point& end);
    
    // Incident management
    bool create_incident(const Incident& incident);
    bool update_incident(const Incident& incident);
    bool close_incident(const std::string& incident_id, const std::string& resolution);
    bool assign_incident(const std::string& incident_id, const std::string& assigned_to);
    std::vector<Incident> get_incidents();
    std::vector<Incident> get_open_incidents();
    std::vector<Incident> get_incidents_by_severity(int severity);
    
    // Threat intelligence
    bool add_threat_indicator(const ThreatIndicator& indicator);
    bool update_threat_indicator(const ThreatIndicator& indicator);
    bool remove_threat_indicator(const std::string& indicator_id);
    std::vector<ThreatIndicator> get_threat_indicators();
    std::vector<ThreatIndicator> get_indicators_by_type(const std::string& type);
    std::vector<ThreatIndicator> get_indicators_by_severity(int severity);
    bool is_threat_indicator(const std::string& value, const std::string& type);
    
    // Correlation
    bool add_correlation_rule(const CorrelationRule& rule);
    bool update_correlation_rule(const CorrelationRule& rule);
    bool remove_correlation_rule(const std::string& rule_id);
    std::vector<CorrelationRule> get_correlation_rules();
    std::vector<Incident> run_correlation();
    std::vector<SecurityEvent> get_related_events(const std::string& event_id);
    
    // Automation and playbooks
    bool add_playbook(const Playbook& playbook);
    bool update_playbook(const Playbook& playbook);
    bool remove_playbook(const std::string& playbook_id);
    std::vector<Playbook> get_playbooks();
    bool execute_playbook(const std::string& playbook_id, const std::map<std::string, std::string>& context);
    bool execute_response_action(const ResponseAction& action, const std::map<std::string, std::string>& parameters);
    
    // Threat hunting
    bool add_hunting_query(const ThreatHuntQuery& query);
    bool update_hunting_query(const ThreatHuntQuery& query);
    bool remove_hunting_query(const std::string& query_id);
    std::vector<ThreatHuntQuery> get_hunting_queries();
    std::vector<std::string> execute_hunt(const std::string& query_id);
    std::vector<std::string> execute_hunt_by_query(const std::string& query);
    
    // Asset management
    bool add_asset(const Asset& asset);
    bool update_asset(const Asset& asset);
    bool remove_asset(const std::string& asset_id);
    std::vector<Asset> get_assets();
    Asset get_asset_by_ip(const std::string& ip_address);
    std::vector<Asset> get_assets_by_risk_score(double min_score);
    std::vector<Asset> get_vulnerable_assets();
    
    // Threat intelligence feeds
    bool add_ti_feed(const std::string& feed_name, const std::vector<ThreatIndicator>& indicators);
    bool update_ti_feeds();
    std::vector<ThreatIndicator> get_ti_feed(const std::string& feed_name);
    std::vector<std::string> get_available_feeds();
    
    // Integration
    bool add_integration(const std::string& name, const std::string& config);
    bool remove_integration(const std::string& name);
    std::unordered_map<std::string, std::string> get_integrations();
    bool test_integration(const std::string& name);
    
    // Analytics and reporting
    std::unordered_map<std::string, uint64_t> get_event_statistics();
    std::unordered_map<std::string, uint64_t> get_incident_statistics();
    std::unordered_map<std::string, uint64_t> get_threat_statistics();
    std::vector<std::string> get_top_threats(int count = 10);
    std::vector<std::string> get_top_vulnerabilities(int count = 10);
    std::vector<Asset> get_top_risk_assets(int count = 10);
    
    // Configuration
    void set_automation_level(AutomationLevel level);
    void enable_auto_correlation(bool enabled);
    void enable_auto_response(bool enabled);
    void enable_auto_hunting(bool enabled);
    void enable_auto_triage(bool enabled);
    void set_retention_period(std::chrono::hours period);
    void set_database_path(const std::string& path);
    
    // Statistics and monitoring
    uint64_t get_events_processed() const { return m_events_processed.load(); }
    uint64_t get_incidents_created() const { return m_incidents_created.load(); }
    uint64_t get_correlations_found() const { return m_correlations_found.load(); }
    uint64_t get_automations_executed() const { return m_automations_executed.load(); }
    uint64_t get_hunts_completed() const { return m_hunts_completed.load(); }
    double get_mttr() const;  // Mean Time To Resolution
    double get_detection_rate() const;
    double get_false_positive_rate() const;
    
    // Reporting
    void enable_reporting(bool enabled);
    std::string generate_xdr_report();
    std::string export_events();
    std::string export_incidents();
    std::string export_threat_intelligence();
    std::string export_statistics();
    
    // Callback functions
    std::function<void(const SecurityEvent&)> on_event_added;
    std::function<void(const Incident&)> on_incident_created;
    std::function<void(const ThreatIndicator&)> on_threat_detected;
    std::function<void(const CorrelationRule&)> on_correlation_found;
    std::function<void(const Playbook&)> on_playbook_executed;
    std::function<void(const std::string&)> on_error;

private:
    // Internal processing methods
    void correlation_worker();
    void automation_worker();
    void hunting_worker();
    void response_worker();
    void intelligence_worker();
    
    // Correlation algorithms
    std::vector<SecurityEvent> find_related_events(const SecurityEvent& event);
    std::vector<ThreatIndicator> find_related_indicators(const SecurityEvent& event);
    bool matches_correlation_rule(const CorrelationRule& rule, const std::vector<SecurityEvent>& events);
    double calculate_correlation_score(const std::vector<SecurityEvent>& events);
    
    // Incident creation and management
    Incident create_incident_from_events(const std::vector<SecurityEvent>& events);
    bool enrich_incident(Incident& incident);
    bool calculate_incident_risk(Incident& incident);
    
    // Automation
    bool execute_playbook_step(const PlaybookStep& step, const std::map<std::string, std::string>& context);
    bool execute_block_ip(const std::map<std::string, std::string>& parameters);
    bool execute_quarantine_file(const std::map<std::string, std::string>& parameters);
    bool execute_isolate_system(const std::map<std::string, std::string>& parameters);
    bool execute_disable_account(const std::map<std::string, std::string>& parameters);
    bool execute_block_domain(const std::map<std::string, std::string>& parameters);
    bool execute_collect_evidence(const std::map<std::string, std::string>& parameters);
    
    // Threat hunting
    std::vector<std::string> execute_kql_query(const std::string& query);
    std::vector<std::string> execute_sql_query(const std::string& query);
    std::vector<std::string> execute_spl_query(const std::string& query);
    bool schedule_hunt_query(const ThreatHuntQuery& query);
    
    // Machine learning
    std::vector<double> extract_event_features(const SecurityEvent& event);
    double calculate_anomaly_score(const std::vector<double>& features);
    bool is_anomalous_event(const SecurityEvent& event);
    void update_ml_model();
    
    // Threat intelligence
    bool fetch_ti_feed(const std::string& feed_name);
    bool parse_ti_feed(const std::string& feed_data, std::vector<ThreatIndicator>& indicators);
    void update_ti_cache();
    
    // Asset management
    bool enrich_asset(Asset& asset);
    double calculate_asset_risk(const Asset& asset);
    std::vector<std::string> get_asset_vulnerabilities(const Asset& asset);
    
    // Integration
    bool send_webhook(const std::string& webhook_url, const std::string& data);
    std::string call_api(const std::string& integration_name, const std::string& endpoint, const std::string& data);
    
    // Utility methods
    std::string generate_uuid();
    std::string get_current_timestamp();
    void log_xdr_event(const std::string& level, const std::string& message);
    void log_security_event(const SecurityEvent& event);
    void log_incident_event(const Incident& incident);
    bool validate_event(const SecurityEvent& event);
    bool validate_incident(const Incident& incident);
    
    // Performance optimization
    void optimize_event_processing();
    void optimize_correlation();
    void optimize_hunting();
    void cleanup_old_data();
    
    // Error handling
    void handle_error(const std::string& operation, const std::string& error);
    void recover_from_error();
    
    // Data persistence
    bool save_events();
    bool load_events();
    bool save_incidents();
    bool load_incidents();
    bool save_indicators();
    bool load_indicators();
    bool save_configuration();
    bool load_configuration();
};

// Event correlator for advanced correlation
class EventCorrelator {
private:
    std::vector<CorrelationRule> m_rules;
    std::mutex m_mutex;
    
public:
    EventCorrelator();
    ~EventCorrelator();
    
    bool add_rule(const CorrelationRule& rule);
    bool remove_rule(const std::string& rule_id);
    std::vector<Incident> correlate_events(const std::vector<SecurityEvent>& events);
    std::vector<SecurityEvent> find_related_events(const SecurityEvent& event);
    
private:
    bool matches_rule(const CorrelationRule& rule, const std::vector<SecurityEvent>& events);
    double calculate_correlation_score(const std::vector<SecurityEvent>& events);
};

// Automation engine for playbook execution
class AutomationEngine {
private:
    std::vector<Playbook> m_playbooks;
    std::unordered_map<std::string, std::function<bool(const std::map<std::string, std::string>&)>> m_actions;
    std::mutex m_mutex;
    
public:
    AutomationEngine();
    ~AutomationEngine();
    
    bool add_playbook(const Playbook& playbook);
    bool remove_playbook(const std::string& playbook_id);
    bool execute_playbook(const std::string& playbook_id, const std::map<std::string, std::string>& context);
    bool register_action(const std::string& name, std::function<bool(const std::map<std::string, std::string>&)> action);
    
private:
    bool execute_step(const PlaybookStep& step, const std::map<std::string, std::string>& context);
    bool evaluate_condition(const std::string& condition, const std::map<std::string, std::string>& context);
};

// Threat hunting engine for proactive threat detection
class ThreatHuntingEngine {
private:
    std::vector<ThreatHuntQuery> m_queries;
    std::mutex m_mutex;
    
public:
    ThreatHuntingEngine();
    ~ThreatHuntingEngine();
    
    bool add_query(const ThreatHuntQuery& query);
    bool remove_query(const std::string& query_id);
    std::vector<std::string> execute_query(const std::string& query_id);
    std::vector<std::string> execute_query_by_string(const std::string& query);
    
private:
    std::vector<std::string> execute_kql_query(const std::string& query);
    std::vector<std::string> execute_sql_query(const std::string& query);
};

#endif // XDR_ENGINE_ENHANCED_H
