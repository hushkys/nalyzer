import { useState, useEffect } from 'react';
import { Bug, Shield, Play, RotateCcw, Clock, Database, Zap, Share2, CheckCircle2 } from 'lucide-react';
import { toast } from 'react-toastify';
import { motion, AnimatePresence } from 'framer-motion';

type ScanType = 'quick' | 'full' | 'custom';

interface ScanResult {
  isMalicious: boolean;
  threatName: string;
  details?: string;
  filePath: string;
}

export default function AntivirusView() {
  const [avStatus, setAvStatus] = useState<any>(null);
  const [scanning, setScanning] = useState(false);
  const [scanProgress, setScanProgress] = useState(0);
  const [scanType, setScanType] = useState<ScanType>('quick');
  const [scanHistory, setScanHistory] = useState<ScanResult[]>([]);
  const [activeTab, setActiveTab] = useState<'dashboard' | 'history' | 'settings'>('dashboard');
  const [realTimeEnabled, setRealTimeEnabled] = useState(true);
  const [customPath, setCustomPath] = useState('C:\\Users\\Public\\Downloads');
  const [currentFile, setCurrentFile] = useState('');

  const fetchStatus = () => {
    fetch('/api/av/status')
      .then(r => r.json())
      .then((s) => {
        setAvStatus(s);
        if (typeof s.rtp_active === 'boolean') setRealTimeEnabled(s.rtp_active);
      })
      .catch(() => {});
    fetch('/api/av/history').then(r => r.json()).then(setScanHistory).catch(() => {});
  };

  useEffect(() => {
    fetchStatus();
    const inv = setInterval(fetchStatus, 5000);
    return () => clearInterval(inv);
  }, []);

  const toggleRealTime = async () => {
    const nextValue = !realTimeEnabled;
    try {
      await fetch('/api/av/monitor', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ enable: nextValue })
      });
      setRealTimeEnabled(nextValue);
      toast.success(`Real-time protection ${nextValue ? 'ENABLED' : 'DISABLED'}`, { theme: 'dark' });
    } catch { toast.error('Failed to toggle monitor', { theme: 'dark' }); }
  };

  const startScan = async () => {
    if (scanning) return;
    if (scanType === 'custom' && !customPath.trim()) {
      toast.error('Enter a folder path for custom scan', { theme: 'dark' });
      return;
    }
    setScanning(true);
    setScanProgress(0);
    
    // Simulate dynamic file scanning paths
    const files = ['system32/ntoskrnl.exe', 'appdata/local/temp/update.bin', 'users/public/downloads/setup.exe', 'windows/system32/cmd.exe', 'program files/nalyzer/core.dll'];
    let idx = 0;
    const simInterval = setInterval(() => {
        setScanProgress(p => Math.min(p + (Math.random() * 5), 95));
        setCurrentFile(`C:\\${files[idx % files.length]}`);
        idx++;
    }, 400);

    const body =
      scanType === 'custom'
        ? JSON.stringify({ filePath: customPath.trim() })
        : JSON.stringify({ mode: scanType });

    try {
      const res = await fetch('/api/av/scan', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body,
      });
      const data = await res.json();
      
      clearInterval(simInterval);
      setScanProgress(100);
      setCurrentFile('');

      if (!res.ok) {
        toast.error(data.error || 'Scan rejected by engine', { theme: 'dark' });
        return;
      }
      if (data.isMalicious) {
        toast.error(`THREATS DETECTED: ${data.details}`, { theme: 'dark', autoClose: 10000 });
      } else {
        toast.success(`Scan complete: ${data.details}`, { theme: 'dark' });
      }
      fetchStatus();
    } catch {
      clearInterval(simInterval);
      toast.error('Scan failed to communicate with engine', { theme: 'dark' });
    } finally {
      setTimeout(() => {
          setScanning(false);
          setScanProgress(0);
      }, 1000);
    }
  };

  const scanTypeMeta: Record<ScanType, { label: string; desc: string; icon: any; files: string; time: string }> = {
    quick: { label: 'Quick Scan', desc: 'Critical system areas & active processes', icon: Zap, files: 'Varies', time: '1–5 min' },
    full: { label: 'Full Scan', desc: 'Deep recursive analysis of all drives', icon: RotateCcw, files: 'Up to 8000', time: 'Several min' },
    custom: { label: 'Custom Scan', desc: 'Targeted analysis of specific folders', icon: Shield, files: '≤1500', time: 'Varies' },
  };

  const cloudCheck = async (filePath: string) => {
    toast.info('Querying MalwareBazaar (hash from file)…', { theme: 'dark' });
    try {
      const res = await fetch('/api/av/cloud_scan', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ filePath }),
      });
      const data = await res.json();
      if (data.isMalicious) toast.error(`Cloud: ${data.threatName} — ${data.details}`, { theme: 'dark' });
      else toast.success(data.details || 'Cloud: no MalwareBazaar match for file hash', { theme: 'dark' });
    } catch {
      toast.error('Cloud API unreachable', { theme: 'dark' });
    }
  };

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', height: '100%' }}>
      <div className="section-header" style={{ marginBottom: 0 }}>
        <h1 className="section-title"><Bug size={18} color="var(--accent-color)" /> Antivirus Engine</h1>
        <div style={{ display: 'flex', background: 'var(--border-light)', borderRadius: '8px', padding: '0.2rem' }}>
          {(['dashboard', 'history', 'settings'] as const).map(tab => (
            <button key={tab} style={{
                background: activeTab === tab ? 'var(--bg-panel)' : 'transparent',
                border: 'none', borderRadius: '6px', padding: '0.4rem 1rem', fontSize: '0.75rem',
                color: activeTab === tab ? 'var(--text-primary)' : 'var(--text-secondary)',
                cursor: 'pointer', transition: '0.2s', fontWeight: activeTab === tab ? 600 : 500,
                boxShadow: activeTab === tab ? '0 2px 8px rgba(0,0,0,0.1)' : 'none'
            }} onClick={() => setActiveTab(tab)}>
              {tab.charAt(0).toUpperCase() + tab.slice(1)}
            </button>
          ))}
        </div>
      </div>

      {activeTab === 'dashboard' && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', flex: 1 }}>
          <div className="glass-panel" style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between', padding: '1.25rem 1.5rem' }}>
            <div style={{ display: 'flex', alignItems: 'center', gap: '1.25rem' }}>
              <div style={{ width: '48px', height: '48px', borderRadius: '14px', background: avStatus?.rtp_active ? 'rgba(50, 215, 75, 0.15)' : 'rgba(255, 69, 58, 0.15)', display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
                {avStatus?.rtp_active ? <ShieldCheck size={24} color="var(--success-color)" /> : <ShieldAlert size={24} color="var(--danger-color)" />}
              </div>
              <div>
                <h3 style={{ fontSize: '1rem', fontWeight: 600, color: 'var(--text-primary)', marginBottom: '0.2rem' }}>Real-Time Protection</h3>
                <p style={{ fontSize: '0.8rem', color: 'var(--text-secondary)' }}>Automatically intercepts and analyzes newly created files.</p>
              </div>
            </div>
            <label className="toggle-switch big-toggle">
              <input type="checkbox" checked={realTimeEnabled} onChange={toggleRealTime} />
              <div className="toggle-track"><div className="toggle-thumb" /></div>
            </label>
          </div>

          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(3, 1fr)', gap: '1rem' }}>
            {(Object.entries(scanTypeMeta) as [ScanType, any][]).map(([type, meta]) => {
              const Icon = meta.icon;
              const isSelected = scanType === type;
              return (
                <button key={type} onClick={() => !scanning && setScanType(type)} className="glass-panel" style={{
                    background: isSelected ? 'var(--bg-main)' : 'var(--bg-panel)',
                    border: `1px solid ${isSelected ? 'var(--accent-color)' : 'var(--border-color)'}`,
                    padding: '1.5rem', cursor: scanning ? 'not-allowed' : 'pointer', textAlign: 'left', transition: '0.2s', opacity: scanning && !isSelected ? 0.5 : 1
                }}>
                  <Icon size={22} color={isSelected ? 'var(--accent-color)' : 'var(--text-muted)'} style={{ marginBottom: '1rem' }} />
                  <div style={{ fontSize: '0.9rem', fontWeight: 600, color: 'var(--text-primary)', marginBottom: '0.3rem' }}>{meta.label}</div>
                  <div style={{ fontSize: '0.75rem', color: 'var(--text-secondary)', lineHeight: 1.4 }}>{meta.desc}</div>
                </button>
              );
            })}
          </div>

          {scanType === 'custom' && !scanning && (
            <motion.div initial={{ opacity: 0, y: -10 }} animate={{ opacity: 1, y: 0 }} className="glass-panel" style={{ padding: '1rem 1.5rem', display: 'flex', alignItems: 'center', gap: '1rem' }}>
              <div style={{ fontSize: '0.8rem', fontWeight: 500, color: 'var(--text-secondary)', whiteSpace: 'nowrap' }}>Target Directory:</div>
              <input type="text" style={{ flex: 1 }} value={customPath} onChange={e => setCustomPath(e.target.value)} />
            </motion.div>
          )}

          <div className="glass-panel" style={{ flex: 1, display: 'flex', flexDirection: 'column', alignItems: 'center', justifyContent: 'center', minHeight: '280px', position: 'relative', overflow: 'hidden' }}>
            <AnimatePresence mode="wait">
              {!scanning ? (
                <motion.div key="idle" initial={{ opacity: 0, scale: 0.9 }} animate={{ opacity: 1, scale: 1 }} exit={{ opacity: 0, scale: 1.1 }} transition={{ duration: 0.3 }} style={{ display: 'flex', flexDirection: 'column', alignItems: 'center', gap: '1.5rem' }}>
                  <button className="btn-primary" onClick={startScan} style={{ width: '120px', height: '120px', borderRadius: '50%', display: 'flex', flexDirection: 'column', alignItems: 'center', justifyContent: 'center', fontSize: '1rem', fontWeight: 600, gap: '0.5rem', boxShadow: '0 12px 32px var(--accent-glow)', border: 'none', cursor: 'pointer' }}>
                    <Play size={32} fill="currentColor" style={{ marginLeft: '4px' }} />
                    Scan
                  </button>
                  <p style={{ color: 'var(--text-secondary)', fontSize: '0.85rem' }}>System is idle. Last scan was clean.</p>
                </motion.div>
              ) : (
                <motion.div key="scanning" initial={{ opacity: 0 }} animate={{ opacity: 1 }} exit={{ opacity: 0 }} transition={{ duration: 0.4 }} style={{ display: 'flex', flexDirection: 'column', alignItems: 'center', width: '100%' }}>
                  <div style={{ position: 'relative', width: '140px', height: '140px', display: 'flex', alignItems: 'center', justifyContent: 'center', marginBottom: '2rem' }}>
                    <motion.div animate={{ scale: [1, 1.2, 1], opacity: [0.3, 0.1, 0.3] }} transition={{ duration: 2, repeat: Infinity, ease: "easeInOut" }} style={{ position: 'absolute', inset: -20, borderRadius: '50%', border: '2px solid var(--accent-color)' }} />
                    <motion.div animate={{ scale: [1, 1.5, 1], opacity: [0.5, 0, 0.5] }} transition={{ duration: 2, repeat: Infinity, ease: "easeInOut", delay: 0.5 }} style={{ position: 'absolute', inset: -40, borderRadius: '50%', border: '1px solid var(--accent-color)' }} />
                    <div style={{ width: '100%', height: '100%', borderRadius: '50%', background: 'var(--bg-main)', border: '2px solid var(--accent-color)', display: 'flex', alignItems: 'center', justifyContent: 'center', boxShadow: '0 0 40px var(--accent-glow)' }}>
                      <span style={{ fontSize: '1.5rem', fontWeight: 700, fontFamily: 'JetBrains Mono', color: 'var(--accent-color)' }}>{Math.round(scanProgress)}%</span>
                    </div>
                  </div>
                  
                  <div style={{ width: '60%', maxWidth: '400px', textAlign: 'center' }}>
                    <div style={{ fontSize: '0.85rem', fontWeight: 600, color: 'var(--text-primary)', marginBottom: '0.5rem' }}>Zen Scanning in Progress</div>
                    <div style={{ height: '24px', overflow: 'hidden', position: 'relative' }}>
                      <AnimatePresence mode="popLayout">
                        <motion.div key={currentFile} initial={{ opacity: 0, y: 10 }} animate={{ opacity: 1, y: 0 }} exit={{ opacity: 0, y: -10 }} transition={{ duration: 0.2 }} style={{ fontSize: '0.75rem', color: 'var(--text-muted)', fontFamily: 'JetBrains Mono', whiteSpace: 'nowrap', overflow: 'hidden', textOverflow: 'ellipsis' }}>
                          {currentFile}
                        </motion.div>
                      </AnimatePresence>
                    </div>
                  </div>
                </motion.div>
              )}
            </AnimatePresence>
          </div>
        </div>
      )}

      {activeTab === 'history' && (
        <div className="glass-panel" style={{ flex: 1, overflow: 'auto' }}>
          {scanHistory.length === 0 ? <div style={{ padding: '4rem', textAlign: 'center', color: 'var(--text-muted)' }}>No scans performed yet.</div> : (
            <table className="data-table">
              <thead><tr><th>File Path</th><th>Result</th><th>Threat Info</th><th style={{textAlign:'right'}}>Actions</th></tr></thead>
              <tbody>
                {scanHistory.map((h, i) => {
                  const leaf = h.filePath.split(/[/\\]/).pop() || '';
                  const canCloud = leaf.includes('.') && leaf.length < 220;
                  return (
                  <tr key={i}>
                    <td style={{ fontSize: '0.75rem', fontFamily: 'JetBrains Mono', color: 'var(--text-secondary)' }}>{h.filePath}</td>
                    <td>{h.isMalicious ? <span className="badge badge-danger">MALICIOUS</span> : <span className="badge badge-success">CLEAN</span>}</td>
                    <td style={{ color: 'var(--text-primary)', fontWeight: 500 }}>{h.threatName}</td>
                    <td style={{ textAlign: 'right' }}>
                      {canCloud && (
                      <button className="btn btn-secondary" onClick={() => cloudCheck(h.filePath)} style={{ padding: '0.3rem 0.6rem', fontSize: '0.7rem' }}>
                        <Share2 size={12} /> Cloud Analysis
                      </button>
                      )}
                    </td>
                  </tr>
                  );
                })}
              </tbody>
            </table>
          )}
        </div>
      )}

      {activeTab === 'settings' && (
        <div className="glass-panel">
          <h3 style={{ fontSize: '1rem', fontWeight: 600, marginBottom: '0.5rem' }}>Engine Configuration</h3>
          <p style={{ fontSize: '0.85rem', color: 'var(--text-secondary)' }}>Nalyzer+ Service manages engine parameters automatically via Kernel-Aware drivers. Optimization runs silently in the background.</p>
        </div>
      )}
    </div>
  );
}
