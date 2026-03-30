#include "advanced_antivirus_engine.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <future>
#include <comdef.h>
#include <objbase.h>
#include <shlobj.h>
#include <wintrust.h>
#include <softpub.h>
#include <mscat.h>

// Constructor
AdvancedAntivirusEngine::AdvancedAntivirusEngine()
    : m_running(false)
    , m_real_time_scanning(false)
    , m_current_mode(ScanMode::ON_DEMAND)
    , m_max_file_size(100 * 1024 * 1024)  // 100MB
    , m_scan_timeout(30000)  // 30 seconds
    , m_heuristics_enabled(true)
    , m_ml_enabled(true)
    , m_sandbox_enabled(true)
    , m_cloud_enabled(true)
    , m_cloud_endpoint("https://api.virustotal.com/v3")
    , m_cache_ttl(std::chrono::minutes(60))
    , m_sandbox_timeout(std::chrono::seconds(120))
    , m_files_scanned(0)
    , m_threats_detected(0)
    , m_false_positives(0)
    , m_start_time(std::chrono::steady_clock::now())
    , m_quarantine_path("C:\\ProgramData\\NalyzerPlus\\Quarantine")
{
    // Initialize thread pool
    m_thread_pool = std::make_unique<ThreadPool>(std::thread::hardware_concurrency());
    
    // Initialize memory pool
    m_memory_pool = std::make_unique<MemoryPool>(1024 * 1024, 100);  // 1MB blocks, 100 blocks
    
    // Initialize file cache
    m_file_cache = std::make_unique<FileCache>(1000, std::chrono::minutes(30));
    
    // Create quarantine directory
    std::filesystem::create_directories(m_quarantine_path);
}

// Destructor
AdvancedAntivirusEngine::~AdvancedAntivirusEngine() {
    stop();
}

// Initialize the antivirus engine
bool AdvancedAntivirusEngine::initialize() {
    try {
        // Initialize COM
        HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
        if (FAILED(hr)) {
            log_event("ERROR", "Failed to initialize COM");
            return false;
        }
        
        // Load ML model if enabled
        if (m_ml_enabled) {
            if (!load_ml_model("models\\antivirus_model.tflite")) {
                log_event("WARNING", "Failed to load ML model, continuing without ML");
                m_ml_enabled = false;
            }
        }
        
        // Setup sandbox if enabled
        if (m_sandbox_enabled) {
            if (!setup_sandbox()) {
                log_event("WARNING", "Failed to setup sandbox, continuing without sandbox");
                m_sandbox_enabled = false;
            }
        }
        
        // Load signatures
        if (!load_signatures("signatures\\signatures.db")) {
            log_event("ERROR", "Failed to load virus signatures");
            return false;
        }
        
        // Load hash database
        load_hash_database();
        
        // Initialize behavior patterns
        initialize_behavior_patterns();
        
        log_event("INFO", "Advanced Antivirus Engine initialized successfully");
        return true;
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Initialization failed: " + std::string(e.what()));
        return false;
    }
}

// Start the antivirus engine
bool AdvancedAntivirusEngine::start() {
    if (m_running.load()) {
        return true;
    }
    
    try {
        m_running.store(true);
        
        // Start worker threads
        m_scan_thread = std::thread(&AdvancedAntivirusEngine::scan_worker, this);
        m_ml_thread = std::thread(&AdvancedAntivirusEngine::ml_worker, this);
        m_sandbox_thread = std::thread(&AdvancedAntivirusEngine::sandbox_worker, this);
        m_behavior_thread = std::thread(&AdvancedAntivirusEngine::behavior_worker, this);
        
        // Start real-time protection if enabled
        if (m_real_time_scanning) {
            start_real_time_protection();
        }
        
        log_event("INFO", "Advanced Antivirus Engine started");
        return true;
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to start engine: " + std::string(e.what()));
        m_running.store(false);
        return false;
    }
}

// Stop the antivirus engine
bool AdvancedAntivirusEngine::stop() {
    if (!m_running.load()) {
        return true;
    }
    
    try {
        m_running.store(false);
        
        // Stop real-time protection
        if (m_real_time_scanning) {
            stop_real_time_protection();
        }
        
        // Notify worker threads
        m_scan_cv.notify_all();
        
        // Wait for threads to finish
        if (m_scan_thread.joinable()) {
            m_scan_thread.join();
        }
        if (m_ml_thread.joinable()) {
            m_ml_thread.join();
        }
        if (m_sandbox_thread.joinable()) {
            m_sandbox_thread.join();
        }
        if (m_behavior_thread.joinable()) {
            m_behavior_thread.join();
        }
        
        // Cleanup
        cleanup_sandbox();
        
        // Uninitialize COM
        CoUninitialize();
        
        log_event("INFO", "Advanced Antivirus Engine stopped");
        return true;
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to stop engine: " + std::string(e.what()));
        return false;
    }
}

// Scan a single file
void AdvancedAntivirusEngine::scan_file(const std::string& file_path) {
    if (!is_valid_path(file_path)) {
        log_event("ERROR", "Invalid file path: " + file_path);
        return;
    }
    
    std::lock_guard<std::mutex> lock(m_scan_mutex);
    m_scan_queue.push(file_path);
    m_scan_cv.notify_one();
}

// Scan a directory
void AdvancedAntivirusEngine::scan_directory(const std::string& dir_path, bool recursive) {
    if (!is_valid_path(dir_path)) {
        log_event("ERROR", "Invalid directory path: " + dir_path);
        return;
    }
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(dir_path)) {
            if (entry.is_regular_file()) {
                scan_file(entry.path().string());
            } else if (entry.is_directory() && recursive) {
                scan_directory(entry.path().string(), recursive);
            }
        }
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to scan directory: " + std::string(e.what()));
    }
}

// Analyze a file for threats
ThreatLevel AdvancedAntivirusEngine::analyze_file(const std::string& file_path) {
    try {
        // Check file size
        auto file_size = std::filesystem::file_size(file_path);
        if (file_size > m_max_file_size) {
            log_event("WARNING", "File too large: " + file_path);
            return ThreatLevel::LOW_RISK;
        }
        
        // Calculate file hash
        std::string file_hash = calculate_file_hash(file_path);
        
        // Check hash database
        auto hash_it = m_hash_database.find(file_hash);
        if (hash_it != m_hash_database.end()) {
            return ThreatLevel::CRITICAL;
        }
        
        // Check cloud reputation
        if (m_cloud_enabled) {
            double reputation = check_reputation(file_hash);
            if (reputation < 0.1) {
                return ThreatLevel::HIGH_RISK;
            }
        }
        
        // Scan signatures
        auto signatures = scan_signatures(file_path);
        if (!signatures.empty()) {
            return ThreatLevel::CRITICAL;
        }
        
        // Heuristics analysis
        if (m_heuristics_enabled) {
            if (analyze_heuristics(file_path)) {
                return ThreatLevel::MEDIUM_RISK;
            }
        }
        
        // ML prediction
        if (m_ml_enabled) {
            auto prediction = predict_with_ml(file_path);
            if (prediction.malicious_probability > 0.8) {
                return ThreatLevel::HIGH_RISK;
            } else if (prediction.malicious_probability > 0.5) {
                return ThreatLevel::MEDIUM_RISK;
            }
        }
        
        // Sandbox analysis
        if (m_sandbox_enabled) {
            auto sandbox_result = run_sandbox_analysis(file_path);
            if (sandbox_result.is_malicious) {
                return ThreatLevel::HIGH_RISK;
            }
        }
        
        return ThreatLevel::SAFE;
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to analyze file: " + std::string(e.what()));
        return ThreatLevel::LOW_RISK;
    }
}

// Scan file against signatures
std::vector<ThreatSignature> AdvancedAntivirusEngine::scan_signatures(const std::string& file_path) {
    std::vector<ThreatSignature> matches;
    
    try {
        // Read file bytes
        auto file_data = read_file_bytes(file_path);
        if (file_data.empty()) {
            return matches;
        }
        
        // Convert to string for pattern matching
        std::string file_str(file_data.begin(), file_data.end());
        
        // Check each signature
        for (const auto& signature : m_signatures) {
            if (matches_signature(file_str, signature)) {
                matches.push_back(signature);
            }
        }
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Signature scanning failed: " + std::string(e.what()));
    }
    
    return matches;
}

// Analyze file behavior
BehaviorPattern AdvancedAntivirusEngine::analyze_behavior(DWORD process_id) {
    BehaviorPattern pattern;
    pattern.process_name = get_process_name(process_id);
    pattern.risk_score = 0.0;
    pattern.detected = std::chrono::system_clock::now();
    
    try {
        // Get process modules
        auto modules = get_process_modules(process_id);
        
        // Check for suspicious modules
        for (const auto& module : modules) {
            if (is_suspicious_module(module)) {
                pattern.suspicious_actions.push_back("Loaded suspicious module: " + module);
                pattern.risk_score += 0.2;
            }
        }
        
        // Check process behavior patterns
        auto it = m_process_behaviors.find(process_id);
        if (it != m_process_behaviors.end()) {
            for (const auto& action : it->second) {
                pattern.suspicious_actions.push_back(action);
                pattern.risk_score += 0.1;
            }
        }
        
        // Check network connections
        auto connections = get_process_connections(process_id);
        for (const auto& conn : connections) {
            if (is_suspicious_connection(conn.remote_ip, conn.remote_port)) {
                pattern.suspicious_actions.push_back("Suspicious network connection: " + conn.remote_ip);
                pattern.risk_score += 0.3;
            }
        }
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Behavior analysis failed: " + std::string(e.what()));
    }
    
    return pattern;
}

// Run sandbox analysis
SandboxResult AdvancedAntivirusEngine::run_sandbox_analysis(const std::string& file_path) {
    SandboxResult result;
    result.file_path = file_path;
    result.is_malicious = false;
    result.confidence = 0.0;
    result.analysis_time = std::chrono::milliseconds(0);
    
    try {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        // Execute in sandbox
        result = execute_in_sandbox(file_path);
        
        auto end_time = std::chrono::high_resolution_clock::now();
        result.analysis_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Sandbox analysis failed: " + std::string(e.what()));
    }
    
    return result;
}

// Predict with ML model
MLPrediction AdvancedAntivirusEngine::predict_with_ml(const std::string& file_path) {
    MLPrediction prediction;
    prediction.malicious_probability = 0.0;
    prediction.confidence = 0.0;
    
    try {
        if (!m_ml_interpreter) {
            return prediction;
        }
        
        // Extract features
        auto features = extract_features(file_path);
        if (features.empty()) {
            return prediction;
        }
        
        // Run inference
        prediction = classify_file(features);
        
    } catch (const std::exception& e) {
        log_event("ERROR", "ML prediction failed: " + std::string(e.what()));
    }
    
    return prediction;
}

// Load ML model
bool AdvancedAntivirusEngine::load_ml_model(const std::string& model_path) {
    try {
        // Load model
        m_ml_model = tflite::FlatBufferModel::BuildFromFile(model_path.c_str());
        if (!m_ml_model) {
            return false;
        }
        
        // Create interpreter
        tflite::InterpreterBuilder builder(*m_ml_model, m_resolver);
        builder(&m_ml_interpreter);
        
        if (!m_ml_interpreter) {
            return false;
        }
        
        // Allocate tensors
        m_ml_interpreter->AllocateTensors();
        
        log_event("INFO", "ML model loaded successfully");
        return true;
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to load ML model: " + std::string(e.what()));
        return false;
    }
}

// Extract features from file
std::vector<double> AdvancedAntivirusEngine::extract_features(const std::string& file_path) {
    std::vector<double> features;
    
    try {
        // File size
        auto file_size = std::filesystem::file_size(file_path);
        features.push_back(static_cast<double>(file_size));
        
        // File extension
        std::string extension = std::filesystem::path(file_path).extension().string();
        features.push_back(static_cast<double>(extension.length()));
        
        // Entropy
        auto file_data = read_file_bytes(file_path);
        double entropy = calculate_entropy(file_data);
        features.push_back(entropy);
        
        // Number of sections (for PE files)
        if (is_pe_file(file_path)) {
            int sections = count_pe_sections(file_path);
            features.push_back(static_cast<double>(sections));
        } else {
            features.push_back(0.0);
        }
        
        // Number of imports
        int imports = count_imports(file_path);
        features.push_back(static_cast<double>(imports));
        
        // Number of exports
        int exports = count_exports(file_path);
        features.push_back(static_cast<double>(exports));
        
        // Suspicious strings
        int suspicious_strings = count_suspicious_strings(file_data);
        features.push_back(static_cast<double>(suspicious_strings));
        
        // API calls
        int api_calls = count_api_calls(file_data);
        features.push_back(static_cast<double>(api_calls));
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Feature extraction failed: " + std::string(e.what()));
    }
    
    return features;
}

// Classify file with ML
MLPrediction AdvancedAntivirusEngine::classify_file(const std::vector<double>& features) {
    MLPrediction prediction;
    prediction.malicious_probability = 0.0;
    prediction.confidence = 0.0;
    prediction.feature_vector = features;
    
    try {
        if (!m_ml_interpreter || features.empty()) {
            return prediction;
        }
        
        // Get input tensor
        float* input = m_ml_interpreter->typed_input_tensor<float>(0);
        
        // Copy features to input tensor
        for (size_t i = 0; i < features.size() && i < m_ml_input_features.size(); ++i) {
            input[i] = static_cast<float>(features[i]);
        }
        
        // Run inference
        m_ml_interpreter->Invoke();
        
        // Get output
        float* output = m_ml_interpreter->typed_output_tensor<float>(0);
        
        prediction.malicious_probability = static_cast<double>(output[0]);
        prediction.confidence = std::abs(output[0] - 0.5) * 2.0;  // Confidence based on distance from 0.5
        
        // Determine malware family
        if (output[0] > 0.5) {
            prediction.predicted_family = "Unknown_Malware";
        } else {
            prediction.predicted_family = "Benign";
        }
        
    } catch (const std::exception& e) {
        log_event("ERROR", "ML classification failed: " + std::string(e.what()));
    }
    
    return prediction;
}

// Worker thread for scanning
void AdvancedAntivirusEngine::scan_worker() {
    while (m_running.load()) {
        std::unique_lock<std::mutex> lock(m_scan_mutex);
        m_scan_cv.wait(lock, [this] { return !m_scan_queue.empty() || !m_running.load(); });
        
        if (!m_running.load()) {
            break;
        }
        
        std::string file_path = m_scan_queue.front();
        m_scan_queue.pop();
        lock.unlock();
        
        // Process file
        ThreatLevel threat_level = analyze_file(file_path);
        
        // Update statistics
        m_files_scanned++;
        
        // Notify callback
        if (threat_level >= ThreatLevel::MEDIUM_RISK && on_threat_detected) {
            on_threat_detected(file_path, threat_level);
        }
        
        if (on_scan_completed) {
            on_scan_completed(file_path);
        }
    }
}

// Worker thread for ML processing
void AdvancedAntivirusEngine::ml_worker() {
    while (m_running.load()) {
        std::unique_lock<std::mutex> lock(m_ml_mutex);
        m_scan_cv.wait(lock, [this] { return !m_ml_queue.empty() || !m_running.load(); });
        
        if (!m_running.load()) {
            break;
        }
        
        std::string file_path = m_ml_queue.front();
        m_ml_queue.pop();
        lock.unlock();
        
        // Process ML prediction
        auto prediction = predict_with_ml(file_path);
        
        // Update statistics
        if (prediction.malicious_probability > 0.8) {
            m_threats_detected++;
        }
    }
}

// Worker thread for sandbox processing
void AdvancedAntivirusEngine::sandbox_worker() {
    while (m_running.load()) {
        std::unique_lock<std::mutex> lock(m_sandbox_mutex);
        m_scan_cv.wait(lock, [this] { return !m_sandbox_queue.empty() || !m_running.load(); });
        
        if (!m_running.load()) {
            break;
        }
        
        std::string file_path = m_sandbox_queue.front();
        m_sandbox_queue.pop();
        lock.unlock();
        
        // Process sandbox analysis
        auto result = run_sandbox_analysis(file_path);
        
        // Update statistics
        if (result.is_malicious) {
            m_threats_detected++;
        }
    }
}

// Worker thread for behavior monitoring
void AdvancedAntivirusEngine::behavior_worker() {
    while (m_running.load()) {
        try {
            // Monitor system processes
            monitor_system_processes();
            
            // Check for suspicious behavior
            for (const auto& [pid, behaviors] : m_process_behaviors) {
                if (is_suspicious_process(pid)) {
                    auto pattern = analyze_behavior(pid);
                    if (pattern.risk_score > 0.7) {
                        m_threats_detected++;
                        // Notify callback
                        if (on_threat_detected) {
                            on_threat_detected("Process " + std::to_string(pid), ThreatLevel::HIGH_RISK);
                        }
                    }
                }
            }
            
            // Sleep for a while
            std::this_thread::sleep_for(std::chrono::seconds(5));
            
        } catch (const std::exception& e) {
            log_event("ERROR", "Behavior monitoring failed: " + std::string(e.what()));
        }
    }
}

// Utility methods
std::string AdvancedAntivirusEngine::calculate_file_hash(const std::string& file_path) {
    // Implementation for SHA-256 hash calculation
    // This is a placeholder - actual implementation would use cryptographic APIs
    return "hash_placeholder";
}

std::vector<uint8_t> AdvancedAntivirusEngine::read_file_bytes(const std::string& file_path) {
    std::vector<uint8_t> data;
    
    try {
        std::ifstream file(file_path, std::ios::binary);
        if (file.is_open()) {
            file.seekg(0, std::ios::end);
            size_t size = file.tellg();
            file.seekg(0, std::ios::beg);
            
            data.resize(size);
            file.read(reinterpret_cast<char*>(data.data()), size);
        }
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to read file: " + std::string(e.what()));
    }
    
    return data;
}

bool AdvancedAntivirusEngine::is_pe_file(const std::string& file_path) {
    try {
        std::ifstream file(file_path, std::ios::binary);
        if (!file.is_open()) {
            return false;
        }
        
        // Read DOS header
        uint16_t dos_header[2];
        file.read(reinterpret_cast<char*>(dos_header), sizeof(dos_header));
        
        // Check for MZ signature
        if (dos_header[0] != 0x5A4D) {  // "MZ"
            return false;
        }
        
        // Read PE header offset
        file.seekg(0x3C);
        uint32_t pe_offset;
        file.read(reinterpret_cast<char*>(&pe_offset), sizeof(pe_offset));
        
        // Read PE signature
        file.seekg(pe_offset);
        uint32_t pe_signature;
        file.read(reinterpret_cast<char*>(&pe_signature), sizeof(pe_signature));
        
        // Check for PE signature
        return pe_signature == 0x00004550;  // "PE\0\0"
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Failed to check PE file: " + std::string(e.what()));
        return false;
    }
}

bool AdvancedAntivirusEngine::matches_signature(const std::string& file_data, const ThreatSignature& signature) {
    try {
        // Check pattern match
        if (std::regex_search(file_data, std::regex(signature.pattern))) {
            return true;
        }
        
        // Check hash match
        std::string file_hash = calculate_file_hash_from_data(file_data);
        if (file_hash == signature.hash) {
            return true;
        }
        
        // Check indicators
        for (const auto& indicator : signature.indicators) {
            if (file_data.find(indicator) != std::string::npos) {
                return true;
            }
        }
        
    } catch (const std::exception& e) {
        log_event("ERROR", "Signature matching failed: " + std::string(e.what()));
    }
    
    return false;
}

void AdvancedAntivirusEngine::log_event(const std::string& level, const std::string& message) {
    std::string timestamp = get_current_timestamp();
    std::string log_entry = "[" + timestamp + "] [" + level + "] AdvancedAntivirusEngine: " + message;
    
    // Log to file
    std::ofstream log_file("antivirus_engine.log", std::ios::app);
    if (log_file.is_open()) {
        log_file << log_entry << std::endl;
    }
    
    // Log to console
    std::cout << log_entry << std::endl;
}

std::string AdvancedAntivirusEngine::get_current_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

bool AdvancedAntivirusEngine::is_valid_path(const std::string& path) {
    return std::filesystem::exists(path) && std::filesystem::is_regular_file(path);
}

// ThreadPool implementation
ThreadPool::ThreadPool(size_t threads) : m_stop(false) {
    for (size_t i = 0; i < threads; ++i) {
        m_workers.emplace_back([this] {
            while (true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(m_queue_mutex);
                    m_condition.wait(lock, [this] { return m_stop || !m_tasks.empty(); });
                    if (m_stop && m_tasks.empty()) {
                        return;
                    }
                    task = std::move(m_tasks.front());
                    m_tasks.pop();
                }
                task();
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(m_queue_mutex);
        m_stop = true;
    }
    m_condition.notify_all();
    for (auto& worker : m_workers) {
        worker.join();
    }
}

// MemoryPool implementation
MemoryPool::MemoryPool(size_t block_size, size_t block_count) 
    : m_block_size(block_size), m_block_count(block_count) {
    // Allocate memory pool
    void* pool_memory = malloc(block_size * block_count);
    
    // Create blocks
    for (size_t i = 0; i < block_count; ++i) {
        Block block;
        block.ptr = static_cast<char*>(pool_memory) + (i * block_size);
        block.size = block_size;
        block.in_use = false;
        m_blocks.push_back(block);
    }
}

MemoryPool::~MemoryPool() {
    // Free memory pool
    if (!m_blocks.empty()) {
        free(m_blocks[0].ptr);
    }
}

void* MemoryPool::allocate() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    for (auto& block : m_blocks) {
        if (!block.in_use) {
            block.in_use = true;
            return block.ptr;
        }
    }
    
    return nullptr;  // Pool exhausted
}

void MemoryPool::deallocate(void* ptr) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    for (auto& block : m_blocks) {
        if (block.ptr == ptr) {
            block.in_use = false;
            break;
        }
    }
}

// FileCache implementation
FileCache::FileCache(size_t max_size, std::chrono::minutes ttl) 
    : m_max_size(max_size), m_ttl(ttl) {
}

bool FileCache::get(const std::string& file_path, std::vector<uint8_t>& data) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_cache.find(file_path);
    if (it != m_cache.end()) {
        auto now = std::chrono::system_clock::now();
        if (now - it->second.cached_time < m_ttl) {
            data = it->second.data;
            return true;
        }
    }
    
    return false;
}

void FileCache::put(const std::string& file_path, const std::vector<uint8_t>& data) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // Remove oldest entry if cache is full
    if (m_cache.size() >= m_max_size) {
        m_cache.erase(m_cache.begin());
    }
    
    CacheEntry entry;
    entry.data = data;
    entry.cached_time = std::chrono::system_clock::now();
    m_cache[file_path] = entry;
}

void FileCache::cleanup() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto now = std::chrono::system_clock::now();
    auto it = m_cache.begin();
    
    while (it != m_cache.end()) {
        if (now - it->second.cached_time > m_ttl) {
            it = m_cache.erase(it);
        } else {
            ++it;
        }
    }
}
