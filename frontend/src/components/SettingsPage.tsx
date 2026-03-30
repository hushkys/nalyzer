import { useState, useEffect, useCallback } from 'react';
import { toast } from 'react-toastify';

interface SettingsState {
  protection_enabled: string;
  firewall_enabled: string;
  webfilter_enabled: string;
  siem_enabled: string;
  xdr_enabled: string;
  monitoring_enabled: string;
  dynfw_enabled: string;
  antivirus_enabled: string;
  log_retention_days: string;
  log_verbosity: string;
  telemetry_interval_sec: string;
  theme: string;
  accent_color: string;
  font_size: string;
  animation_speed: string;
  auto_block_threats: string;
  xdr_auto_remediate: string;
  log_export_format: string;
}

const DEFAULT_SETTINGS: SettingsState = {
  protection_enabled: 'true',
  firewall_enabled: 'true',
  webfilter_enabled: 'true',
  siem_enabled: 'true',
  xdr_enabled: 'true',
  monitoring_enabled: 'true',
  dynfw_enabled: 'true',
  antivirus_enabled: 'false',
  log_retention_days: '2',
  log_verbosity: 'normal',
  telemetry_interval_sec: '3',
  theme: 'dark',
  accent_color: '#06b6d4',
  font_size: '13',
  animation_speed: 'normal',
  auto_block_threats: 'false',
  xdr_auto_remediate: 'true',
  log_export_format: 'csv',
};

interface SettingsPageProps {
  onThemeChange: (theme: string) => void;
  onAccentChange: (accent: string) => void;
  onProtectionChange: (enabled: boolean) => void;
}

function normalizeSettings(raw: unknown): Partial<SettingsState> {
  if (!raw || typeof raw !== 'object') return {};
  const o = raw as Record<string, unknown>;
  const keys = Object.keys(DEFAULT_SETTINGS) as (keyof SettingsState)[];
  const out: Partial<SettingsState> = {};
  for (const k of keys) {
    const v = o[k as string];
    if (v !== undefined && v !== null && String(v).length > 0) {
      out[k] = String(v);
    }
  }
  return out;
}

export default function SettingsPage({ onThemeChange, onAccentChange, onProtectionChange }: SettingsPageProps) {
  const [settings, setSettings] = useState<SettingsState>(DEFAULT_SETTINGS);
  const [loading, setLoading] = useState(true);
  const [loadError, setLoadError] = useState<string | null>(null);
  const [saving, setSaving] = useState(false);
  const [showDisableConfirm, setShowDisableConfirm] = useState(false);
  const [disableTimer, setDisableTimer] = useState('permanent');
  const [activeSection, setActiveSection] = useState<'main' | 'appearance' | 'logging' | 'network' | 'advanced'>('main');

  const fetchSettings = useCallback(async () => {
    setLoadError(null);
    setLoading(true);
    const controller = new AbortController();
    const timeoutId = window.setTimeout(() => controller.abort(), 15000);
    try {
      const res = await fetch('/api/settings', { signal: controller.signal });
      const text = await res.text();
      if (!res.ok) throw new Error(`HTTP ${res.status}`);
      let parsed: unknown;
      try {
        parsed = JSON.parse(text);
      } catch {
        throw new Error('Invalid response');
      }
      const merged = normalizeSettings(parsed);
      setSettings(prev => ({ ...prev, ...merged }));
      if (merged.accent_color) onAccentChange(merged.accent_color);
      if (merged.theme) onThemeChange(merged.theme);
      if (merged.protection_enabled !== undefined) {
        onProtectionChange(merged.protection_enabled === 'true');
      }
    } catch (e) {
      const msg = (e as Error).name === 'AbortError' ? 'Načítání vypršelo (timeout).' : 'Nepodařilo se načíst nastavení.';
      setLoadError(msg);
      toast.error(msg, { theme: 'dark' });
    } finally {
      clearTimeout(timeoutId);
      setLoading(false);
    }
  }, [onAccentChange, onThemeChange, onProtectionChange]);

  useEffect(() => { fetchSettings(); }, [fetchSettings]);

  const saveSettings = async (overrides?: Partial<SettingsState>) => {
    setSaving(true);
    const toSave = { ...settings, ...overrides };
    try {
      const res = await fetch('/api/settings', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(toSave)
      });
      const result = await res.json();
      if (result.success) {
        setSettings(toSave);
        toast.success('Settings saved', { theme: 'dark', autoClose: 1500 });
      } else { toast.error('Save failed', { theme: 'dark' }); }
    } catch { toast.error('Network error', { theme: 'dark' }); }
    finally { setSaving(false); }
  };

  const handleToggle = (key: keyof SettingsState) => {
    const newVal = settings[key] === 'true' ? 'false' : 'true';
    const updated = { ...settings, [key]: newVal };
    setSettings(updated);
    saveSettings({ [key]: newVal });

    if (key === 'protection_enabled') onProtectionChange(newVal === 'true');
  };

  const handleDisableProtection = async () => {
    try {
      await fetch('/api/system/disable', { method: 'POST' });
      const updated = { ...settings, protection_enabled: 'false' };
      setSettings(updated);
      onProtectionChange(false);
      toast.warning('Protection disabled', { theme: 'dark', autoClose: 5000 });

      if (disableTimer !== 'permanent') {
        const minutes = disableTimer === '15m' ? 15 : disableTimer === '1h' ? 60 : 0;
        if (minutes > 0) {
          setTimeout(async () => {
            await fetch('/api/system/enable', { method: 'POST' });
            const re = { ...settings, protection_enabled: 'true' };
            setSettings(re);
            onProtectionChange(true);
            toast.success('Protection automatically re-enabled', { theme: 'dark' });
          }, minutes * 60 * 1000);
        }
      }
    } catch { toast.error('Failed to disable protection', { theme: 'dark' }); }
    setShowDisableConfirm(false);
  };

  const handleEnableProtection = async () => {
    try {
      await fetch('/api/system/enable', { method: 'POST' });
      const updated = { ...settings, protection_enabled: 'true' };
      setSettings(updated);
      onProtectionChange(true);
      toast.success('Protection ENABLED', { theme: 'dark' });
    } catch { toast.error('Failed to enable protection', { theme: 'dark' }); }
  };

  const handleCleanupLogs = async () => {
    try {
      await fetch('/api/logs/cleanup', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ days: parseInt(settings.log_retention_days) })
      });
      toast.success('Logs cleaned up', { theme: 'dark' });
    } catch { toast.error('Cleanup failed', { theme: 'dark' }); }
  };

  const exportConfig = () => {
    const blob = new Blob([JSON.stringify(settings, null, 2)], { type: 'application/json' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = `nalyzer-config-${new Date().toISOString().slice(0,10)}.json`;
    a.click();
    URL.revokeObjectURL(url);
  };

  const importConfig = () => {
    const input = document.createElement('input');
    input.type = 'file';
    input.accept = '.json';
    input.onchange = (e: any) => {
      const file = e.target.files[0];
      if (!file) return;
      const reader = new FileReader();
      reader.onload = (ev) => {
        try {
          const data = JSON.parse(ev.target?.result as string);
          setSettings(prev => ({ ...prev, ...data }));
          saveSettings(data);
        } catch { toast.error('Invalid config file', { theme: 'dark' }); }
      };
      reader.readAsText(file);
    };
    input.click();
  };

  const Toggle = ({ settingKey, disabled }: { settingKey: keyof SettingsState; disabled?: boolean }) => (
    <label className="toggle-switch" style={{ opacity: disabled ? 0.4 : 1 }}>
      <input
        type="checkbox"
        checked={settings[settingKey] === 'true'}
        onChange={() => !disabled && handleToggle(settingKey)}
      />
      <div className="toggle-track"><div className="toggle-thumb" /></div>
    </label>
  );

  const isProtected = settings.protection_enabled === 'true';

  const safeInt = (raw: string, fallback: number, min: number, max: number) => {
    const n = parseInt(raw, 10);
    if (!Number.isFinite(n)) return fallback;
    return Math.min(max, Math.max(min, n));
  };

  const sections = [
    { id: 'main', label: 'Protection' },
    { id: 'appearance', label: 'Appearance' },
    { id: 'logging', label: 'Logging' },
    { id: 'network', label: 'Network' },
    { id: 'advanced', label: 'Advanced' },
  ] as const;

  if (loading) {
    return (
      <div className="settings-page-root page-fill">
        <div className="section-header">
          <h1 className="section-title">Settings</h1>
        </div>
        <div className="glass-panel settings-loading-panel">
          <div className="settings-loading-spinner" aria-hidden />
          <p>Načítání nastavení…</p>
        </div>
      </div>
    );
  }

  return (
    <div className="settings-page-root page-fill">
      {loadError && (
        <div className="settings-error-banner" role="alert">
          <span>{loadError}</span>
          <button type="button" className="btn btn-primary" style={{ marginLeft: 'auto', fontSize: '0.7rem', padding: '0.35rem 0.65rem' }} onClick={() => fetchSettings()}>
            Zkusit znovu
          </button>
        </div>
      )}
      <div className="section-header">
        <h1 className="section-title">Settings</h1>
        <div style={{ display: 'flex', gap: '0.4rem', flexWrap: 'wrap' }}>
          <button type="button" className="btn" onClick={fetchSettings}>Reload</button>
          <button type="button" className="btn btn-primary" onClick={exportConfig} disabled={saving}>Export config</button>
          <button type="button" className="btn" onClick={importConfig}>Import</button>
        </div>
      </div>

      <div style={{ display: 'grid', gridTemplateColumns: '160px 1fr', gap: '0.75rem', flex: 1, minHeight: 0 }}>
        {/* Section tabs */}
        <div className="glass-panel" style={{ display: 'flex', flexDirection: 'column', gap: '0.15rem', padding: '0.5rem', alignSelf: 'start' }}>
          {sections.map(s => (
            <button
              key={s.id}
              className={`nav-item ${activeSection === s.id ? 'active' : ''}`}
              onClick={() => setActiveSection(s.id)}
            >
              <span className="nav-label">{s.label}</span>
            </button>
          ))}
        </div>

        <div>
          {/* ─── MAIN / PROTECTION ─────────────────────────────────────────── */}
          {activeSection === 'main' && (
            <div className="glass-panel">
              {/* Master DISABLE switch */}
              <div style={{
                padding: '1rem',
                background: isProtected ? 'rgba(16,185,129,0.05)' : 'rgba(244,63,94,0.08)',
                border: `1px solid ${isProtected ? 'rgba(16,185,129,0.2)' : 'rgba(244,63,94,0.4)'}`,
                borderRadius: '6px',
                marginBottom: '1.5rem'
              }}>
                <div style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between', marginBottom: '0.75rem' }}>
                  <div>
                    <div style={{ fontSize: '0.9rem', fontWeight: 700, fontFamily: 'JetBrains Mono' }}>
                      <span style={{ color: isProtected ? 'var(--success-color)' : 'var(--danger-color)' }}>
                        {isProtected ? 'PROTECTION ACTIVE' : 'PROTECTION DISABLED'}
                      </span>
                    </div>
                    <div style={{ fontSize: '0.68rem', color: 'var(--text-secondary)', marginTop: '0.25rem' }}>
                      {isProtected ? 'All security modules are active and protecting your system.' : 'Warning: All security protections are currently OFF.'}
                    </div>
                  </div>
                  <label className="toggle-switch big-toggle">
                    <input
                      type="checkbox"
                      checked={isProtected}
                      onChange={() => isProtected ? setShowDisableConfirm(true) : handleEnableProtection()}
                    />
                    <div className="toggle-track"><div className="toggle-thumb" /></div>
                  </label>
                </div>
              </div>

              {/* Module toggles */}
              <div className="glass-panel-header">Module control</div>
              <div className="settings-section">
                {[
                  { key: 'firewall_enabled' as const,    label: 'Firewall',           desc: 'Windows Firewall rule management (block apps, IPs, ports)' },
                  { key: 'webfilter_enabled' as const,   label: 'Web Filter',          desc: 'DNS sinkhole blocking via hosts file' },
                  { key: 'siem_enabled' as const,        label: 'SIEM / Log Engine',   desc: 'Security event collection and log storage' },
                  { key: 'xdr_enabled' as const,         label: 'XDR Engine',          desc: 'Extended detection & response — behavioral analysis' },
                  { key: 'xdr_auto_remediate' as const,  label: 'XDR Auto-Remedy',     desc: 'Automatically kill processes identified as active threats' },
                  { key: 'monitoring_enabled' as const,  label: 'System Monitoring',   desc: 'CPU, RAM, disk, and network performance tracking' },
                  { key: 'dynfw_enabled' as const,       label: 'Dynamic Firewall',    desc: 'Live threat intelligence feeds from Turris Sentinel, Abuse.ch' },
                  { key: 'antivirus_enabled' as const,   label: 'Antivirus Engine',    desc: 'Hash-based and signature scanning (ClamAV — requires setup)' },
                  { key: 'auto_block_threats' as const,  label: 'Auto-Block Threats',  desc: 'Automatically block IPs from threat intelligence feeds' },
                ].map(({ key, label, desc }) => (
                  <div className="settings-row" key={key}>
                    <div>
                      <div style={{ display: 'flex', alignItems: 'center', gap: '0.4rem' }}>
                        <span className="settings-label">{label}</span>
                      </div>
                      <div className="settings-description">{desc}</div>
                    </div>
                    <Toggle settingKey={key} disabled={!isProtected && key !== 'antivirus_enabled'} />
                  </div>
                ))}
              </div>
            </div>
          )}

          {/* ─── APPEARANCE ─────────────────────────────────────────────────── */}
          {activeSection === 'appearance' && (
            <div className="glass-panel">
              <div className="glass-panel-header">Appearance</div>
              <div className="settings-section">
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Design Aesthetics</div>
                    <div className="settings-description">Forced: Premium Midnight Cyber (Maximum Contrast)</div>
                  </div>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Accent Color</div>
                    <div className="settings-description">Primary highlight color (requires restart)</div>
                  </div>
                  <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
                    <input
                      type="color"
                      value={settings.accent_color}
                      onChange={e => {
                        const v = e.target.value;
                        setSettings(p => ({ ...p, accent_color: v }));
                        onAccentChange(v);
                      }}
                      style={{ width: '40px', height: '28px', border: 'none', background: 'none', cursor: 'pointer', padding: 0 }}
                    />
                    <span style={{ fontFamily: 'JetBrains Mono', fontSize: '0.7rem', color: 'var(--text-secondary)' }}>{settings.accent_color}</span>
                    <button className="btn btn-primary" style={{ fontSize: '0.65rem', padding: '0.2rem 0.5rem' }}
                      onClick={() => saveSettings()}>Apply</button>
                  </div>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Font Size</div>
                    <div className="settings-description">Base font size in pixels</div>
                  </div>
                  <div style={{ display: 'flex', alignItems: 'center', gap: '0.75rem', width: '200px' }}>
                    <input type="range" min="11" max="18" value={safeInt(settings.font_size, 13, 11, 18)}
                      onChange={e => setSettings(p => ({ ...p, font_size: e.target.value }))} />
                    <span style={{ fontFamily: 'JetBrains Mono', fontSize: '0.7rem', width: '30px', flexShrink: 0 }}>{settings.font_size}px</span>
                  </div>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Animation Speed</div>
                    <div className="settings-description">Speed of UI transitions and animations</div>
                  </div>
                  <select value={settings.animation_speed}
                    onChange={e => { setSettings(p => ({ ...p, animation_speed: e.target.value })); saveSettings({ animation_speed: e.target.value }); }}
                    style={{ width: '120px' }}>
                    <option value="fast">Fast</option>
                    <option value="normal">Normal</option>
                    <option value="slow">Slow</option>
                    <option value="off">Off</option>
                  </select>
                </div>
              </div>
            </div>
          )}

          {/* ─── LOGGING ────────────────────────────────────────────────────── */}
          {activeSection === 'logging' && (
            <div className="glass-panel">
              <div className="glass-panel-header">Logging configuration</div>
              <div className="settings-section">
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Log Retention Period</div>
                    <div className="settings-description">Delete logs older than this many days (0 = keep forever)</div>
                  </div>
                  <div style={{ display: 'flex', alignItems: 'center', gap: '0.75rem', width: '250px' }}>
                    <input type="range" min="0" max="90" value={safeInt(settings.log_retention_days, 2, 0, 90)}
                      onChange={e => setSettings(p => ({ ...p, log_retention_days: e.target.value }))} />
                    <span style={{ fontFamily: 'JetBrains Mono', fontSize: '0.7rem', width: '55px', flexShrink: 0 }}>
                      {parseInt(settings.log_retention_days) === 0 ? '∞' : `${settings.log_retention_days}d`}
                    </span>
                  </div>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Log Verbosity</div>
                    <div className="settings-description">How much detail to log</div>
                  </div>
                  <select value={settings.log_verbosity}
                    onChange={e => { setSettings(p => ({ ...p, log_verbosity: e.target.value })); saveSettings({ log_verbosity: e.target.value }); }}
                    style={{ width: '120px' }}>
                    <option value="minimal">Minimal</option>
                    <option value="normal">Normal</option>
                    <option value="verbose">Verbose</option>
                    <option value="debug">Debug</option>
                  </select>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Telemetry Interval</div>
                    <div className="settings-description">How often to collect system metrics</div>
                  </div>
                  <select value={settings.telemetry_interval_sec}
                    onChange={e => { setSettings(p => ({ ...p, telemetry_interval_sec: e.target.value })); saveSettings({ telemetry_interval_sec: e.target.value }); }}
                    style={{ width: '120px' }}>
                    <option value="1">1 second</option>
                    <option value="3">3 seconds</option>
                    <option value="5">5 seconds</option>
                    <option value="10">10 seconds</option>
                    <option value="30">30 seconds</option>
                    <option value="60">1 minute</option>
                  </select>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Export Format</div>
                    <div className="settings-description">Default format for log exports</div>
                  </div>
                  <select value={settings.log_export_format}
                    onChange={e => { setSettings(p => ({ ...p, log_export_format: e.target.value })); saveSettings({ log_export_format: e.target.value }); }}
                    style={{ width: '120px' }}>
                    <option value="csv">CSV</option>
                    <option value="json">JSON</option>
                  </select>
                </div>

                <div className="settings-row">
                  <div>
                    <div className="settings-label">Manual Cleanup</div>
                    <div className="settings-description">Delete all logs older than the retention period now</div>
                  </div>
                  <div style={{ display: 'flex', gap: '0.5rem' }}>
                    <button className="btn" onClick={() => { saveSettings(); toast.info('Retention settings saved', { theme: 'dark' }); }}>
                      Save Retention
                    </button>
                    <button type="button" className="btn btn-danger" onClick={handleCleanupLogs}>
                      Clean now
                    </button>
                  </div>
                </div>
              </div>
            </div>
          )}

          {/* ─── NETWORK ────────────────────────────────────────────────────── */}
          {activeSection === 'network' && (
            <div className="glass-panel">
              <div className="glass-panel-header" style={{ marginBottom: '1rem' }}>Network Configuration</div>
              <div style={{ color: 'var(--text-secondary)', fontSize: '0.75rem', padding: '2rem', textAlign: 'center' }}>
                Client/Server mode (remote management) is planned for a future release.<br />
                <span style={{ fontSize: '0.65rem', marginTop: '0.5rem', display: 'block' }}>Fáze 0 v TODO — TLS 1.3, JWT auth, SSH tunnel</span>
              </div>
            </div>
          )}

          {/* ─── ADVANCED ───────────────────────────────────────────────────── */}
          {activeSection === 'advanced' && (
            <div className="glass-panel">
              <div className="glass-panel-header">Advanced</div>
              <div className="settings-section">
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Export Full Configuration</div>
                    <div className="settings-description">Download all settings as JSON backup</div>
                  </div>
                  <button type="button" className="btn btn-primary" onClick={exportConfig}>Export</button>
                </div>
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Import Configuration</div>
                    <div className="settings-description">Restore settings from a previously exported file</div>
                  </div>
                  <button type="button" className="btn" onClick={importConfig}>Import</button>
                </div>
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Reset to Defaults</div>
                    <div className="settings-description">Reset all settings to factory defaults</div>
                  </div>
                  <button type="button" className="btn btn-danger" onClick={() => {
                    if (confirm('Reset all settings to defaults?')) {
                      saveSettings(DEFAULT_SETTINGS);
                    }
                  }}>
                    Reset all
                  </button>
                </div>
                <div className="settings-row">
                  <div>
                    <div className="settings-label">Application Version</div>
                    <div className="settings-description">Nalyzer+ Security Suite</div>
                  </div>
                  <span style={{ fontFamily: 'JetBrains Mono', fontSize: '0.7rem', color: 'var(--accent-color)' }}>v3.0.0</span>
                </div>
              </div>
            </div>
          )}

          {/* ─── DANGER ZONE ────────────────────────────────────────────────── */}
          <div className="glass-panel" style={{ border: '1px solid rgba(255,45,85,0.3)', marginTop: '2rem' }}>
            <div className="glass-panel-header" style={{ color: 'var(--danger-color)' }}>Danger zone</div>
            <div className="settings-section">
              <div className="settings-row" style={{ border: 'none' }}>
                <div style={{ flex: 1 }}>
                  <div className="settings-label" style={{ color: 'var(--danger-color)' }}>Absolute Uninstall</div>
                  <div className="settings-description">
                    Completely remove Nalyzer+ from this system. This will wipe all logs, 
                    databases, signatures, and configuration files permanently.
                  </div>
                </div>
                <button type="button" className="btn btn-danger" onClick={async () => {
                  if (confirm('ARE YOU ABSOLUTELY SURE? This will launch the system uninstaller to wipe the entire installation.')) {
                    try {
                      const res = await fetch('/api/system/uninstall', { method: 'POST' });
                      const data = await res.json();
                      if (data.success) {
                        toast.info("Uninstaller launched. Closing Nalyzer+...", { theme: 'dark' });
                        setTimeout(() => window.close(), 2000);
                      } else {
                        toast.error(data.error || "Failed to trigger uninstaller.", { theme: 'dark' });
                      }
                    } catch {
                      toast.error("Network error.", { theme: 'dark' });
                    }
                  }
                }}>
                  Absolute uninstall
                </button>
              </div>
            </div>
          </div>
        </div>
      </div>

      {/* Disable Confirm Modal */}
      {showDisableConfirm && (
        <div className="modal-overlay">
          <div className="modal-content glass-panel" style={{ width: '440px', maxWidth: '90vw', padding: '1.5rem', border: '1px solid var(--danger-color)' }}>
            <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', marginBottom: '1rem', color: 'var(--danger-color)' }}>
              <h2 style={{ fontSize: '0.95rem', fontFamily: 'JetBrains Mono' }}>Disable protection?</h2>
            </div>
            <p style={{ color: 'var(--text-secondary)', fontSize: '0.78rem', lineHeight: 1.6, marginBottom: '1rem' }}>
              This will disable <strong style={{ color: 'var(--text-primary)' }}>all security features</strong> including the firewall, web filter, XDR engine, and threat detection. Your system will be unprotected.
            </p>
            <div style={{ marginBottom: '1rem' }}>
              <div style={{ fontSize: '0.72rem', color: 'var(--text-secondary)', marginBottom: '0.4rem' }}>Re-enable automatically after:</div>
              <select value={disableTimer} onChange={e => setDisableTimer(e.target.value)} style={{ width: '100%' }}>
                <option value="15m">15 minutes</option>
                <option value="1h">1 hour</option>
                <option value="restart">Until restart</option>
                <option value="permanent">Permanently (until manually enabled)</option>
              </select>
            </div>
            <div style={{ display: 'flex', justifyContent: 'flex-end', gap: '0.5rem' }}>
              <button className="btn" onClick={() => setShowDisableConfirm(false)}>Cancel</button>
              <button type="button" className="btn btn-danger" onClick={handleDisableProtection}>
                Disable protection
              </button>
            </div>
          </div>
        </div>
      )}
    </div>
  );
}
