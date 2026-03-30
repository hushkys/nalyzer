import { useState, useEffect, useRef } from 'react';
import { Monitor, Cpu, HardDrive, Wifi, Activity, RefreshCw, Clock } from 'lucide-react';
import {
  LineChart, Line, AreaChart, Area, XAxis, YAxis, CartesianGrid,
  Tooltip, ResponsiveContainer, Legend
} from 'recharts';

interface MetricPoint {
  t: string;
  cpu: number;
  ram: number;
  gpu: number;   // New
  temp: number;
  netUp: number;
  netDown: number;  // New
  sockets: number;
  processes: number;
}

interface DetailedMetrics {
  cpuUsage: number;
  ramUsage: number;
  gpuUsage: number; // New
  cpuTemp: number;  // New
  gpuTemp: number;  // New
  totalRam: number;
  usedRam: number;
  availableRam: number;
  totalDisk: number;
  freeDisk: number;
  systemUptimeSeconds: number;
  activeSocketsCount: number;
  runningProcessesCount: number;
  netBytesSent: number;
  netBytesRecv: number;
  diskReadBytes: number;
  diskWriteBytes: number;
}

interface ServiceInfo {
  name: string;
  displayName: string;
  status: string;
}

const fmtGB = (b: number) => b === 0 ? '0' : (b / 1073741824).toFixed(1);
const fmtMB = (b: number) => b === 0 ? '0' : (b / 1048576).toFixed(0);
const fmtUptime = (s: number) => {
  const d = Math.floor(s / 86400);
  const h = Math.floor((s % 86400) / 3600);
  const m = Math.floor((s % 3600) / 60);
  return d > 0 ? `${d}d ${h}h ${m}m` : `${h}h ${m}m`;
};

const TooltipStyle = {
  contentStyle: {
    background: 'rgba(3,3,8,0.97)',
    border: '1px solid rgba(255,255,255,0.1)',
    borderRadius: '4px',
    fontFamily: 'JetBrains Mono',
    fontSize: '0.68rem'
  }
};

export default function MonitoringView() {
  const [metrics, setMetrics] = useState<DetailedMetrics | null>(null);
  const [history, setHistory] = useState<MetricPoint[]>([]);
  const [services, setServices] = useState<ServiceInfo[]>([]);
  const [activeTab, setActiveTab] = useState<'CHARTS' | 'SERVICES'>('CHARTS');
  const [interval, setIntervalMs] = useState(3000);
  const [timeRange, setTimeRange] = useState<'1m' | '5m' | '15m' | '30m'>('5m');
  const prevNet = useRef({ sent: 0, recv: 0 });
  const prevDisk = useRef({ read: 0, write: 0 });
  const [netDelta, setNetDelta] = useState({ sent: 0, recv: 0 });
  const [diskDelta, setDiskDelta] = useState({ read: 0, write: 0 });

  const fetchData = async () => {
    try {
      const [resMetrics, resServices] = await Promise.all([
        window.fetch('/api/monitoring/detailed'),
        window.fetch('/api/monitoring/services')
      ]);
      const data: DetailedMetrics = await resMetrics.json();
      const svcs: ServiceInfo[] = await resServices.json();
      setMetrics(data);
      setServices(svcs);

      const now = new Date().toLocaleTimeString('en', { hour12: false, hour: '2-digit', minute: '2-digit', second: '2-digit' });
      setHistory(prev => {
        const point: MetricPoint = {
          t: now,
          cpu: Math.round(data.cpuUsage * 10) / 10,
          ram: Math.round(data.ramUsage * 10) / 10,
          gpu: Math.round(data.gpuUsage * 10) / 10,
          temp: Math.round(data.cpuTemp * 10) / 10,
          sockets: data.activeSocketsCount,
          processes: data.runningProcessesCount,
        };
        const maxPoints = timeRange === '1m' ? 20 : timeRange === '5m' ? 100 : timeRange === '15m' ? 180 : 360;
        return [...prev, point].slice(-maxPoints);
      });

      // Network delta
      if (prevNet.current.sent > 0) {
        setNetDelta({
          sent: Math.max(0, data.netBytesSent - prevNet.current.sent),
          recv: Math.max(0, data.netBytesRecv - prevNet.current.recv),
        });
      }
      prevNet.current = { sent: data.netBytesSent, recv: data.netBytesRecv };

      // Disk delta
      if (prevDisk.current.read > 0) {
        setDiskDelta({
          read: Math.max(0, data.diskReadBytes - prevDisk.current.read),
          write: Math.max(0, data.diskWriteBytes - prevDisk.current.write),
        });
      }
      prevDisk.current = { read: data.diskReadBytes, write: data.diskWriteBytes };
    } catch {}
  };

  useEffect(() => {
    fetchData();
    const intv = setInterval(fetchData, interval);
    return () => clearInterval(intv);
  }, [interval, timeRange]);

  const cpuColor = (v: number) => v > 85 ? 'var(--danger-color)' : v > 60 ? 'var(--warning-color)' : 'var(--accent-color)';
  const ramColor = (v: number) => v > 90 ? 'var(--danger-color)' : v > 70 ? 'var(--warning-color)' : 'var(--purple-color)';
  const tempColor = (v: number) => v > 80 ? 'var(--danger-color)' : v > 65 ? 'var(--warning-color)' : 'var(--success-color)';

  const diskPct = metrics ? Math.round(((metrics.totalDisk - metrics.freeDisk) / metrics.totalDisk) * 100) : 0;

  return (
    <>
      <div className="section-header">
        <h1 className="section-title"><Monitor size={17} color="var(--accent-color)" /> System Health</h1>
        <div style={{ display: 'flex', gap: '0.4rem', alignItems: 'center' }}>
          <select value={interval} onChange={e => setIntervalMs(Number(e.target.value))} style={{ fontSize: '0.68rem', padding: '0.2rem 0.4rem' }}>
            <option value={1000}>1s</option>
            <option value={3000}>3s</option>
            <option value={10000}>10s</option>
          </select>
          {(['1m','5m','15m','30m'] as const).map(r => (
            <button key={r} className={`tab-btn ${timeRange === r ? 'active' : ''}`} onClick={() => setTimeRange(r)}>{r}</button>
          ))}
          <button className="btn" onClick={fetchData}><RefreshCw size={12} /></button>
        </div>
      </div>

      <div className="tab-group" style={{ marginBottom: '1rem' }}>
        <button className={`tab-btn ${activeTab === 'CHARTS' ? 'active' : ''}`} onClick={() => setActiveTab('CHARTS')}>Charts & Stats</button>
        <button className={`tab-btn ${activeTab === 'SERVICES' ? 'active' : ''}`} onClick={() => setActiveTab('SERVICES')}>Windows Services ({services.length})</button>
      </div>

      {activeTab === 'CHARTS' ? (
        <>
          {/* KPI Cards */}
          <div style={{ display: 'grid', gridTemplateColumns: 'repeat(6, 1fr)', gap: '0.6rem', marginBottom: '1rem' }}>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: `3px solid ${cpuColor(metrics?.cpuUsage || 0)}` }}>
              <div className="kpi-label">CPU Usage</div>
              <div className="kpi-value">{metrics?.cpuUsage.toFixed(1)}%</div>
            </div>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: `3px solid ${ramColor(metrics?.ramUsage || 0)}` }}>
              <div className="kpi-label">RAM Usage</div>
              <div className="kpi-value">{metrics?.ramUsage.toFixed(1)}%</div>
            </div>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: '3px solid #f97316' }}>
              <div className="kpi-label">GPU Usage</div>
              <div className="kpi-value">{metrics?.gpuUsage.toFixed(1)}%</div>
            </div>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: `3px solid ${tempColor(metrics?.cpuTemp || 0)}` }}>
              <div className="kpi-label">CPU Temp</div>
              <div className="kpi-value">{metrics?.cpuTemp.toFixed(1)}°C</div>
            </div>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: '3px solid #10b981' }}>
              <div className="kpi-label">Disk Usage</div>
              <div className="kpi-value">{diskPct}%</div>
            </div>
            <div className="kpi-card glass-panel-hover" style={{ borderLeft: '3px solid var(--accent-color)' }}>
              <div className="kpi-label">Uptime</div>
              <div className="kpi-value" style={{ fontSize: '0.9rem' }}>{fmtUptime(metrics?.systemUptimeSeconds || 0)}</div>
            </div>
          </div>

          {/* Charts */}
          <div style={{ display: 'grid', gridTemplateColumns: '1fr 1fr', gap: '0.75rem' }}>
            <div className="glass-panel" style={{ height: '200px', display: 'flex', flexDirection: 'column' }}>
              <div className="glass-panel-header"><Cpu size={11} /> CPU & GPU Load</div>
              <div style={{ flex: 1 }}>
                <ResponsiveContainer width="100%" height="100%">
                  <AreaChart data={history} margin={{ top: 5, right: 5, left: -25, bottom: 0 }}>
                    <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.04)" vertical={false} />
                    <XAxis dataKey="t" hide />
                    <YAxis stroke="rgba(255,255,255,0.15)" fontSize={9} fontFamily="JetBrains Mono" domain={[0, 100]} />
                    <Tooltip {...TooltipStyle} />
                    <Area type="monotone" dataKey="cpu" name="CPU %" stroke="#06b6d4" fill="rgba(6,182,212,0.15)" isAnimationActive={false} dot={false} />
                    <Area type="monotone" dataKey="gpu" name="GPU %" stroke="#f97316" fill="rgba(249,115,22,0.1)" isAnimationActive={false} dot={false} />
                  </AreaChart>
                </ResponsiveContainer>
              </div>
            </div>

            <div className="glass-panel" style={{ height: '200px', display: 'flex', flexDirection: 'column' }}>
              <div className="glass-panel-header"><Activity size={11} /> CPU Temperature History</div>
              <div style={{ flex: 1 }}>
                <ResponsiveContainer width="100%" height="100%">
                  <LineChart data={history} margin={{ top: 5, right: 5, left: -25, bottom: 0 }}>
                    <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.04)" vertical={false} />
                    <XAxis dataKey="t" hide />
                    <YAxis stroke="rgba(255,255,255,0.15)" fontSize={9} fontFamily="JetBrains Mono" domain={[30, 100]} />
                    <Tooltip {...TooltipStyle} />
                    <Line type="monotone" dataKey="temp" name="Temp °C" stroke="#ef4444" strokeWidth={2} isAnimationActive={false} dot={false} />
                  </LineChart>
                </ResponsiveContainer>
              </div>
            </div>
          </div>

            <div className="glass-panel" style={{ height: '200px', display: 'flex', flexDirection: 'column', gridColumn: '1 / -1', marginTop: '0.75rem' }}>
              <div className="glass-panel-header"><Wifi size={11} /> Real-time Network Traffic (MB/s)</div>
              <div style={{ flex: 1 }}>
                <ResponsiveContainer width="100%" height="100%">
                  <AreaChart data={history} margin={{ top: 5, right: 5, left: -25, bottom: 0 }}>
                    <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.04)" vertical={false} />
                    <XAxis dataKey="t" hide />
                    <YAxis stroke="rgba(255,255,255,0.15)" fontSize={9} fontFamily="JetBrains Mono" />
                    <Tooltip contentStyle={{ background: 'rgba(0,0,0,0.8)', border: '1px solid rgba(255,255,255,0.1)' }} />
                    <Area type="monotone" dataKey="netDown" name="Download MB/s" stroke="#3b82f6" fill="rgba(59,130,246,0.2)" isAnimationActive={false} dot={false} />
                    <Area type="monotone" dataKey="netUp" name="Upload MB/s" stroke="#10b981" fill="rgba(16,185,129,0.2)" isAnimationActive={false} dot={false} />
                  </AreaChart>
                </ResponsiveContainer>
              </div>
            </div>

          <div className="glass-panel" style={{ marginTop: '0.75rem' }}>
            <div className="glass-panel-header"><Wifi size={11} /> Network & Storage Activity</div>
            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(4, 1fr)', gap: '1rem', padding: '0.5rem 0' }}>
              {[
                { label: 'Read Bytes', value: fmtGB(metrics?.diskReadBytes || 0) + ' GB', color: '#8b5cf6' },
                { label: 'Write Bytes', value: fmtGB(metrics?.diskWriteBytes || 0) + ' GB', color: '#ec4899' },
                { label: 'Data Sent', value: fmtGB(metrics?.netBytesSent || 0) + ' GB', color: '#10b981' },
                { label: 'Data Recv', value: fmtGB(metrics?.netBytesRecv || 0) + ' GB', color: '#06b6d4' },
              ].map(m => (
                <div key={m.label}>
                  <div style={{ fontSize: '0.55rem', color: 'var(--text-secondary)', textTransform: 'uppercase' }}>{m.label}</div>
                  <div style={{ fontSize: '1.2rem', fontWeight: 700, fontFamily: 'JetBrains Mono', color: m.color }}>{m.value}</div>
                </div>
              ))}
            </div>
          </div>
        </>
      ) : (
        <div className="glass-panel" style={{ overflow: 'auto', maxHeight: '600px' }}>
          <table className="data-table">
            <thead>
              <tr>
                <th>Service Name</th>
                <th>Display Name</th>
                <th>Status</th>
              </tr>
            </thead>
            <tbody>
              {services.map((s, i) => (
                <tr key={i}>
                  <td style={{ fontSize: '0.7rem', fontFamily: 'JetBrains Mono' }}>{s.name}</td>
                  <td style={{ fontSize: '0.7rem' }}>{s.displayName}</td>
                  <td>
                    <span className={`badge ${s.status === 'RUNNING' ? 'badge-success' : 'badge-danger'}`}>
                      {s.status}
                    </span>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}
    </>
  );
}
