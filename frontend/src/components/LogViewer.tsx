import { useState, useEffect } from 'react';
import { Search, Download, RefreshCw, Terminal } from 'lucide-react';

type LogType = 'ALL' | 'FIREWALL' | 'WEBFILTER' | 'SECURITY' | 'THREAT_INTEL' | 'SETTINGS' | 'ADMIN' | 'XDR';
type TimeRange = 'all' | '1h' | '6h' | '24h' | '7d';

interface LogEntry {
  id: number;
  timestamp: string;
  type: string;
  details: string;
}

const TYPE_COLORS: Record<string, string> = {
  FIREWALL: '#0ea5e9',
  WEBFILTER: '#a855f7',
  SECURITY: '#f43f5e',
  THREAT_INTEL: '#f59e0b',
  XDR: '#f43f5e',
  DEFAULT: '#94a3b8',
};

function getTypeColor(type: string): string {
  for (const [key, color] of Object.entries(TYPE_COLORS)) {
    if (type.includes(key)) return color;
  }
  return TYPE_COLORS.DEFAULT;
}

const TIME_SINCE: Record<TimeRange, string> = {
  all: '',
  '1h': new Date(Date.now() - 3600000).toISOString().replace('T', ' ').slice(0, 19),
  '6h': new Date(Date.now() - 21600000).toISOString().replace('T', ' ').slice(0, 19),
  '24h': new Date(Date.now() - 86400000).toISOString().replace('T', ' ').slice(0, 19),
  '7d': new Date(Date.now() - 604800000).toISOString().replace('T', ' ').slice(0, 19),
};

export default function LogViewer() {
  const [logs, setLogs] = useState<LogEntry[]>([]);
  const [loading, setLoading] = useState(true);
  const [search, setSearch] = useState('');
  const [typeFilter, setTypeFilter] = useState<LogType>('ALL');
  const [timeRange, setTimeRange] = useState<TimeRange>('all');
  const [autoRefresh, setAutoRefresh] = useState(true);
  const [selectedLog, setSelectedLog] = useState<LogEntry | null>(null);

  const fetchLogs = async () => {
    try {
      const params = new URLSearchParams();
      if (typeFilter !== 'ALL') params.set('type', typeFilter);
      if (timeRange !== 'all') params.set('since', TIME_SINCE[timeRange]);
      params.set('limit', '300');

      const res = await fetch(`/api/logs?${params}`);
      const data = await res.json();
      setLogs(data);
    } catch { } finally { setLoading(false); }
  };

  useEffect(() => {
    fetchLogs();
    if (!autoRefresh) return;
    const intv = setInterval(fetchLogs, 8000);
    return () => clearInterval(intv);
  }, [typeFilter, timeRange, autoRefresh]);

  const filtered = logs.filter(l => {
    if (!search) return true;
    const q = search.toLowerCase();
    return l.details.toLowerCase().includes(q) || l.type.toLowerCase().includes(q) || l.id.toString().includes(q);
  });

  const exportCSV = () => {
    const header = 'ID,Timestamp,Type,Details\n';
    const rows = filtered.map(l =>
      `${l.id},"${l.timestamp}","${l.type}","${l.details.replace(/"/g, '""')}"`
    ).join('\n');
    const blob = new Blob([header + rows], { type: 'text/csv' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = `nalyzer-logs-${new Date().toISOString().slice(0, 10)}.csv`;
    a.click();
    URL.revokeObjectURL(url);
  };

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', height: '100%' }}>
      <div className="section-header" style={{ marginBottom: 0 }}>
        <h2 className="section-title">
          <Terminal size={18} color="var(--accent-color)" />
          SIEM Console
        </h2>
        <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center' }}>
          <div style={{ position: 'relative', width: '240px' }}>
            <Search size={14} style={{ position: 'absolute', left: '0.6rem', top: '50%', transform: 'translateY(-50%)', color: 'var(--text-muted)' }} />
            <input type="text" placeholder="Filter events..." value={search} onChange={e => setSearch(e.target.value)} style={{ width: '100%', paddingLeft: '2rem', height: '30px', fontSize: '0.8rem', borderRadius: '8px' }} />
          </div>
          <button className="btn btn-secondary" onClick={exportCSV} style={{ padding: '0.3rem 0.6rem', fontSize: '0.75rem' }}><Download size={14} /> Export</button>
        </div>
      </div>

      <div style={{ display: 'flex', gap: '1rem', flex: 1, overflow: 'hidden' }}>
        {/* Left Sidebar Filters (macOS style) */}
        <div className="glass-panel" style={{ width: '220px', padding: '1rem', display: 'flex', flexDirection: 'column', gap: '1.5rem', overflowY: 'auto' }}>
          <div>
            <div style={{ fontSize: '0.65rem', fontWeight: 600, color: 'var(--text-muted)', textTransform: 'uppercase', letterSpacing: '0.05em', marginBottom: '0.5rem' }}>Time Range</div>
            <div style={{ display: 'flex', flexDirection: 'column', gap: '0.2rem' }}>
              {(['all', '1h', '6h', '24h', '7d'] as TimeRange[]).map(r => (
                <button key={r} onClick={() => setTimeRange(r)} style={{
                  background: timeRange === r ? 'var(--accent-glow)' : 'transparent',
                  color: timeRange === r ? 'var(--accent-color)' : 'var(--text-secondary)',
                  border: 'none', padding: '0.4rem 0.6rem', borderRadius: '6px', textAlign: 'left', fontSize: '0.8rem', cursor: 'pointer', fontWeight: timeRange === r ? 500 : 400
                }}>
                  {r === 'all' ? 'All Time' : `Last ${r}`}
                </button>
              ))}
            </div>
          </div>

          <div>
            <div style={{ fontSize: '0.65rem', fontWeight: 600, color: 'var(--text-muted)', textTransform: 'uppercase', letterSpacing: '0.05em', marginBottom: '0.5rem' }}>Event Source</div>
            <div style={{ display: 'flex', flexDirection: 'column', gap: '0.2rem' }}>
              {(['ALL', 'FIREWALL', 'WEBFILTER', 'SECURITY', 'THREAT_INTEL', 'XDR'] as LogType[]).map(t => (
                <button key={t} onClick={() => setTypeFilter(t)} style={{
                  background: typeFilter === t ? 'var(--bg-main)' : 'transparent',
                  color: typeFilter === t ? 'var(--text-primary)' : 'var(--text-secondary)',
                  border: 'none', padding: '0.4rem 0.6rem', borderRadius: '6px', textAlign: 'left', fontSize: '0.8rem', cursor: 'pointer', fontWeight: typeFilter === t ? 500 : 400
                }}>
                  {t === 'ALL' ? 'All Sources' : t.replace('_', ' ')}
                </button>
              ))}
            </div>
          </div>

          <div style={{ marginTop: 'auto', display: 'flex', alignItems: 'center', gap: '0.5rem', fontSize: '0.75rem', color: 'var(--text-secondary)' }}>
            <input type="checkbox" checked={autoRefresh} onChange={() => setAutoRefresh(!autoRefresh)} id="live-tail" />
            <label htmlFor="live-tail" style={{ cursor: 'pointer', display: 'flex', alignItems: 'center', gap: '0.4rem' }}>
              Live Tail {autoRefresh && <RefreshCw size={10} className="spin" color="var(--accent-color)" />}
            </label>
          </div>
        </div>

        {/* Main Console Area */}
        <div className="glass-panel" style={{ flex: 1, padding: 0, display: 'flex', flexDirection: 'column', overflow: 'hidden', background: 'var(--bg-app)' }}>
          <div style={{ background: 'var(--bg-sidebar)', padding: '0.5rem 1rem', borderBottom: '1px solid var(--border-light)', fontSize: '0.7rem', color: 'var(--text-muted)', display: 'flex', justifyContent: 'space-between' }}>
            <span>{filtered.length} events found</span>
            <span style={{ fontFamily: 'JetBrains Mono' }}>System Event Log</span>
          </div>
          
          <div style={{ flex: 1, overflow: 'auto', padding: '0.5rem', fontFamily: 'JetBrains Mono, monospace', fontSize: '0.75rem', color: 'var(--text-secondary)' }}>
            {loading && logs.length === 0 ? (
              <div style={{ padding: '2rem', textAlign: 'center', color: 'var(--text-muted)' }}>Indexing logs...</div>
            ) : filtered.length === 0 ? (
              <div style={{ padding: '2rem', textAlign: 'center', color: 'var(--text-muted)' }}>No logs match the current filters.</div>
            ) : (
              <div style={{ display: 'flex', flexDirection: 'column' }}>
                {filtered.map(log => {
                  const color = getTypeColor(log.type);
                  const isSelected = selectedLog?.id === log.id;
                  return (
                    <div key={log.id} onClick={() => setSelectedLog(isSelected ? null : log)} style={{
                      display: 'flex', gap: '1rem', padding: '0.3rem 0.5rem', cursor: 'pointer',
                      background: isSelected ? 'var(--bg-sidebar)' : 'transparent',
                      borderRadius: '4px', borderLeft: isSelected ? `2px solid ${color}` : '2px solid transparent'
                    }}>
                      <span style={{ color: 'var(--text-muted)', flexShrink: 0, width: '130px' }}>{log.timestamp}</span>
                      <span style={{ color: color, fontWeight: 600, flexShrink: 0, width: '110px' }}>{log.type}</span>
                      <span style={{ color: isSelected ? 'var(--text-primary)' : 'inherit', whiteSpace: isSelected ? 'normal' : 'nowrap', overflow: isSelected ? 'visible' : 'hidden', textOverflow: 'ellipsis' }}>
                        {log.details}
                      </span>
                    </div>
                  );
                })}
              </div>
            )}
          </div>
        </div>
      </div>
    </div>
  );
}
