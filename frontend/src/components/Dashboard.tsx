import { useState, useEffect, useRef } from 'react';
import {
  Area, PieChart, Pie, Cell,
  XAxis, YAxis, Tooltip, ResponsiveContainer,
  AreaChart, BarChart, Bar, CartesianGrid, Legend
} from 'recharts';
import { Activity, ShieldCheck, Cpu, HardDrive, Wifi, ShieldAlert, Zap, Lock, Globe, Server, AlertCircle } from 'lucide-react';
import { motion } from 'framer-motion';

interface DashboardProps { protectionEnabled?: boolean; }

const TooltipStyle = {
  contentStyle: {
    background: 'var(--bg-panel-solid)',
    border: '1px solid var(--border-color)',
    borderRadius: '8px',
    fontSize: '12px',
    boxShadow: '0 4px 6px -1px rgb(0 0 0 / 0.1)',
  },
  itemStyle: { color: 'var(--text-primary)' },
  labelStyle: { color: 'var(--text-muted)', marginBottom: '4px' },
};

export default function Dashboard({ protectionEnabled = true }: DashboardProps) {
  const [tel, setTel] = useState({
    totalDiskSpace: 0,
    freeDiskSpace: 0,
    systemUptimeSeconds: 0,
    activeSocketsCount: 0,
    runningProcessesCount: 0,
    cpuUsage: 0,
    ramUsage: 0,
    topCpuProcesses: [] as { name: string; usageMb: number }[],
  });
  const [threatCount, setThreatCount] = useState(0);
  const [incidentsList, setIncidentsList] = useState<any[]>([]);
  const [history, setHistory] = useState<any[]>([]);
  const [vpn, setVpn] = useState({ isActive: false, ipAddress: '' });
  const [postureScore, setPostureScore] = useState(0);
  const [ioRates, setIoRates] = useState({ up: 0, down: 0 });
  const prevDetailedRef = useRef<Record<string, number> | null>(null);

  useEffect(() => {
    let unmounted = false;
    const fetchAll = async () => {
      try {
        const [telRes, incRes, vpnRes, postureRes, detRes] = await Promise.all([
          fetch('/api/telemetry').then(r => r.json()),
          fetch('/api/incidents').then(r => r.json()),
          fetch('/api/vpn_status').then(r => r.json()),
          fetch('/api/security_posture').then(r => r.json()),
          fetch('/api/monitoring/detailed').then(r => r.json()).catch(() => ({})),
        ]);
        if (unmounted) return;

        const nextDet = detRes && typeof detRes === 'object' ? detRes : null;
        const prevSnap = prevDetailedRef.current;
        if (prevSnap && nextDet) {
          setIoRates({
            up: Math.max(0, ((nextDet.netBytesSent ?? 0) - (prevSnap.netBytesSent ?? 0)) / 3),
            down: Math.max(0, ((nextDet.netBytesRecv ?? 0) - (prevSnap.netBytesRecv ?? 0)) / 3),
          });
        }
        prevDetailedRef.current = nextDet;

        setTel(telRes);
        setThreatCount(incRes.length);
        setIncidentsList(Array.isArray(incRes) ? incRes.slice(0, 5) : []);
        setVpn(vpnRes);
        const total = postureRes.length || 1;
        setPostureScore(Math.round((postureRes.filter((v: any) => v.isMitigated).length / total) * 100));

        const ts = new Date().toLocaleTimeString('en', { hour12: false, hour: '2-digit', minute: '2-digit', second: '2-digit' });
        setHistory(prev =>
          [
            ...prev,
            { 
              t: ts, 
              cpu: Math.round((telRes.cpuUsage ?? 0)), 
              ram: Math.round((telRes.ramUsage ?? 0)), 
              netUp: Math.max(0, ((nextDet?.netBytesSent ?? 0) - (prevSnap?.netBytesSent ?? 0)) / 1024 / 1024 / 3), 
              netDown: Math.max(0, ((nextDet?.netBytesRecv ?? 0) - (prevSnap?.netBytesRecv ?? 0)) / 1024 / 1024 / 3) 
            },
          ].slice(-30)
        );
      } catch {}
    };
    fetchAll();
    const intv = setInterval(fetchAll, 3000);
    return () => { unmounted = true; clearInterval(intv); };
  }, []);

  const diskUsedPct = tel.totalDiskSpace ? Math.round(((tel.totalDiskSpace - tel.freeDiskSpace) / tel.totalDiskSpace) * 100) : 0;
  const safetyScore = Math.max(0, 100 - Math.min(threatCount * 18, 95));
  
  const fmtBps = (n: number) => {
    if (!n || n < 0) return '0 KB/s';
    if (n < 1048576) return `${(n / 1024).toFixed(1)} KB/s`;
    return `${(n / 1048576).toFixed(1)} MB/s`;
  };

  const container = {
    hidden: { opacity: 0 },
    show: { opacity: 1, transition: { staggerChildren: 0.05 } }
  };

  const item = {
    hidden: { opacity: 0, y: 10 },
    show: { opacity: 1, y: 0, transition: { type: 'tween', duration: 0.3 } }
  };

  const cpuData = [{ name: 'Used', value: tel.cpuUsage }, { name: 'Free', value: 100 - tel.cpuUsage }];
  const ramData = [{ name: 'Used', value: tel.ramUsage }, { name: 'Free', value: 100 - tel.ramUsage }];

  return (
    <div className="flex flex-col gap-6 w-full max-w-[1400px] mx-auto pb-8">
      {/* Header */}
      <div className="flex flex-col md:flex-row md:items-end justify-between gap-4 mt-2">
        <div>
          <h1 className="text-3xl font-bold text-primary tracking-tight">Security Dashboard</h1>
          <p className="text-sm text-muted mt-1">Real-time threat monitoring and system metrics</p>
        </div>
        <div className="flex items-center gap-3 bg-panel border border-border px-4 py-2 rounded-lg shadow-sm">
          <div className="flex flex-col items-end">
            <span className="text-[10px] font-bold text-muted uppercase tracking-wider">Engine Status</span>
            <span className={`text-sm font-semibold ${protectionEnabled ? 'text-status-success' : 'text-status-critical'}`}>
              {protectionEnabled ? 'Protection Active' : 'Disabled'}
            </span>
          </div>
          <div className={`w-10 h-10 rounded-full flex items-center justify-center ${protectionEnabled ? 'bg-emerald-100 text-emerald-600 dark:bg-emerald-900/30 dark:text-emerald-400' : 'bg-red-100 text-red-600 dark:bg-red-900/30 dark:text-red-400'}`}>
            <ShieldCheck size={20} />
          </div>
        </div>
      </div>

      <motion.div variants={container} initial="hidden" animate="show" className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-4">
        
        {/* SCORE CARD */}
        <motion.div variants={item} className="mac-panel p-5 flex flex-col justify-between relative overflow-hidden bg-slate-50 dark:bg-zinc-900/50">
          <div className="flex items-center justify-between z-10">
            <h3 className="text-sm font-semibold text-secondary">Safety Score</h3>
            <ShieldAlert size={16} className="text-accent" />
          </div>
          <div className="mt-4 z-10">
            <div className="text-5xl font-black text-primary tracking-tighter">{safetyScore}<span className="text-2xl text-muted font-bold">%</span></div>
            <div className="text-xs font-medium text-muted mt-2 uppercase tracking-widest">{postureScore}% Policy Compliance</div>
          </div>
          <div className="absolute -right-4 -bottom-4 opacity-[0.03] dark:opacity-[0.05] pointer-events-none">
            <ShieldCheck size={140} />
          </div>
        </motion.div>

        {/* THREATS CARD */}
        <motion.div variants={item} className="mac-panel p-5 flex flex-col justify-between">
          <div className="flex items-center justify-between">
            <h3 className="text-sm font-semibold text-secondary">Active Threats</h3>
            <AlertCircle size={16} className={threatCount > 0 ? 'text-status-critical' : 'text-muted'} />
          </div>
          <div className="mt-4">
            <div className={`text-5xl font-black tracking-tighter ${threatCount > 0 ? 'text-status-critical' : 'text-primary'}`}>{threatCount}</div>
            <div className="text-xs font-medium text-muted mt-2 uppercase tracking-widest">Awaiting resolution</div>
          </div>
        </motion.div>

        {/* NETWORK CARD */}
        <motion.div variants={item} className="mac-panel p-5 flex flex-col justify-between">
          <div className="flex items-center justify-between mb-4">
            <h3 className="text-sm font-semibold text-secondary">Network I/O</h3>
            <Wifi size={16} className="text-status-success" />
          </div>
          <div className="space-y-3">
            <div>
              <div className="flex justify-between text-xs mb-1">
                <span className="text-muted font-medium">Download</span>
                <span className="text-primary font-bold">{fmtBps(ioRates.down)}</span>
              </div>
              <div className="w-full bg-slate-200 dark:bg-zinc-800 rounded-full h-1.5"><div className="bg-blue-500 h-1.5 rounded-full" style={{ width: `${Math.min(100, (ioRates.down / 10485760) * 100)}%` }}></div></div>
            </div>
            <div>
              <div className="flex justify-between text-xs mb-1">
                <span className="text-muted font-medium">Upload</span>
                <span className="text-primary font-bold">{fmtBps(ioRates.up)}</span>
              </div>
              <div className="w-full bg-slate-200 dark:bg-zinc-800 rounded-full h-1.5"><div className="bg-emerald-500 h-1.5 rounded-full" style={{ width: `${Math.min(100, (ioRates.up / 10485760) * 100)}%` }}></div></div>
            </div>
          </div>
        </motion.div>

        {/* SYSTEM CARD */}
        <motion.div variants={item} className="mac-panel p-5 flex flex-col justify-between">
          <div className="flex items-center justify-between mb-2">
            <h3 className="text-sm font-semibold text-secondary">System Nodes</h3>
            <Server size={16} className="text-purple-500" />
          </div>
          <div className="grid grid-cols-2 gap-2 mt-2">
            <div className="bg-surface rounded-md p-2 border border-border-light text-center">
              <div className="text-lg font-bold text-primary">{tel.runningProcessesCount}</div>
              <div className="text-[10px] text-muted uppercase font-semibold">Processes</div>
            </div>
            <div className="bg-surface rounded-md p-2 border border-border-light text-center">
              <div className="text-lg font-bold text-primary">{tel.activeSocketsCount}</div>
              <div className="text-[10px] text-muted uppercase font-semibold">Sockets</div>
            </div>
          </div>
        </motion.div>

        {/* MAIN CHART */}
        <motion.div variants={item} className="md:col-span-2 lg:col-span-3 mac-panel p-5 flex flex-col min-h-[320px]">
          <div className="flex items-center justify-between mb-6">
            <h3 className="text-sm font-semibold text-primary">Live Telemetry</h3>
            <div className="flex gap-4">
              <div className="flex items-center gap-2"><div className="w-2 h-2 rounded-full bg-accent"/><span className="text-xs text-secondary font-medium">CPU %</span></div>
              <div className="flex items-center gap-2"><div className="w-2 h-2 rounded-full bg-purple-500"/><span className="text-xs text-secondary font-medium">RAM %</span></div>
            </div>
          </div>
          <div className="flex-1 w-full min-h-[220px]">
            <ResponsiveContainer width="100%" height="100%">
              <AreaChart data={history} margin={{ top: 5, right: 0, left: -20, bottom: 0 }}>
                <defs>
                  <linearGradient id="cpuArea" x1="0" y1="0" x2="0" y2="1">
                    <stop offset="5%" stopColor="var(--accent)" stopOpacity={0.15} />
                    <stop offset="95%" stopColor="var(--accent)" stopOpacity={0} />
                  </linearGradient>
                  <linearGradient id="ramArea" x1="0" y1="0" x2="0" y2="1">
                    <stop offset="5%" stopColor="#a855f7" stopOpacity={0.15} />
                    <stop offset="95%" stopColor="#a855f7" stopOpacity={0} />
                  </linearGradient>
                </defs>
                <CartesianGrid strokeDasharray="3 3" vertical={false} stroke="var(--border-color)" />
                <XAxis dataKey="t" tick={{ fontSize: 11, fill: 'var(--text-muted)' }} tickMargin={10} axisLine={false} tickLine={false} minTickGap={30} />
                <YAxis axisLine={false} tickLine={false} tick={{ fontSize: 11, fill: 'var(--text-muted)' }} domain={[0, 100]} />
                <Tooltip {...TooltipStyle} />
                <Area type="monotone" dataKey="cpu" stroke="var(--accent)" strokeWidth={2} fillOpacity={1} fill="url(#cpuArea)" isAnimationActive={false} />
                <Area type="monotone" dataKey="ram" stroke="#a855f7" strokeWidth={2} fillOpacity={1} fill="url(#ramArea)" isAnimationActive={false} />
              </AreaChart>
            </ResponsiveContainer>
          </div>
        </motion.div>

        {/* HARDWARE GAUGES */}
        <motion.div variants={item} className="mac-panel p-5 flex flex-col gap-6">
          <h3 className="text-sm font-semibold text-primary">Hardware Utilization</h3>
          
          <div className="flex items-center gap-4">
            <div className="w-[80px] h-[80px] flex-shrink-0">
              <ResponsiveContainer width="100%" height="100%">
                <PieChart>
                  <Pie data={cpuData} innerRadius={28} outerRadius={36} paddingAngle={2} dataKey="value" stroke="none" isAnimationActive={false}>
                    <Cell fill="var(--accent)" />
                    <Cell fill="var(--border-color)" />
                  </Pie>
                </PieChart>
              </ResponsiveContainer>
            </div>
            <div className="flex flex-col">
              <div className="flex items-center gap-2"><Cpu size={14} className="text-muted"/> <span className="text-sm font-bold text-primary">{Math.round(tel.cpuUsage)}%</span></div>
              <span className="text-xs text-secondary mt-0.5">CPU Usage</span>
            </div>
          </div>

          <div className="flex items-center gap-4">
            <div className="w-[80px] h-[80px] flex-shrink-0">
              <ResponsiveContainer width="100%" height="100%">
                <PieChart>
                  <Pie data={ramData} innerRadius={28} outerRadius={36} paddingAngle={2} dataKey="value" stroke="none" isAnimationActive={false}>
                    <Cell fill="#a855f7" />
                    <Cell fill="var(--border-color)" />
                  </Pie>
                </PieChart>
              </ResponsiveContainer>
            </div>
            <div className="flex flex-col">
              <div className="flex items-center gap-2"><Activity size={14} className="text-muted"/> <span className="text-sm font-bold text-primary">{Math.round(tel.ramUsage)}%</span></div>
              <span className="text-xs text-secondary mt-0.5">Memory Usage</span>
            </div>
          </div>
        </motion.div>

        {/* THREAT LOGS */}
        <motion.div variants={item} className="md:col-span-2 mac-panel flex flex-col overflow-hidden h-[300px]">
          <div className="px-5 py-4 border-b border-border bg-slate-50/50 dark:bg-zinc-900/30 flex justify-between items-center">
            <h3 className="text-sm font-semibold text-primary">Recent Incidents</h3>
            <span className="text-xs text-muted font-medium">{incidentsList.length} items</span>
          </div>
          <div className="flex-1 overflow-y-auto p-2">
            {incidentsList.length === 0 ? (
              <div className="h-full flex flex-col items-center justify-center opacity-50">
                <ShieldCheck size={32} className="text-emerald-500 mb-2" />
                <span className="text-sm font-medium">No threats detected</span>
              </div>
            ) : (
              <table className="w-full text-left text-sm">
                <tbody>
                  {incidentsList.map((inc, i) => (
                    <tr key={i} className="hover:bg-slate-50 dark:hover:bg-zinc-800/50 border-b border-border-light last:border-0 transition-colors">
                      <td className="p-3 w-[100px]">
                        <span className={`badge ${inc.severity.toLowerCase().includes('high') || inc.severity.toLowerCase().includes('critical') ? 'badge-danger' : 'badge-warning'}`}>
                          {inc.severity}
                        </span>
                      </td>
                      <td className="p-3 text-secondary truncate max-w-[200px]" title={inc.message}>{inc.message}</td>
                      <td className="p-3 text-muted text-xs text-right whitespace-nowrap">{inc.timestamp?.substring(11, 19)}</td>
                    </tr>
                  ))}
                </tbody>
              </table>
            )}
          </div>
        </motion.div>

        {/* QUICK ACTIONS */}
        <motion.div variants={item} className="md:col-span-2 mac-panel p-5">
           <h3 className="text-sm font-semibold text-primary mb-4">Quick Operations</h3>
           <div className="grid grid-cols-2 md:grid-cols-4 gap-3">
             <button className="flex flex-col items-center justify-center gap-3 bg-surface border border-border-light rounded-xl p-4 hover:border-accent hover:text-accent transition-all text-secondary">
               <Zap size={20} />
               <span className="text-xs font-semibold">Fast Scan</span>
             </button>
             <button className="flex flex-col items-center justify-center gap-3 bg-surface border border-border-light rounded-xl p-4 hover:border-red-500 hover:text-red-500 transition-all text-secondary">
               <Lock size={20} />
               <span className="text-xs font-semibold">Lockdown</span>
             </button>
             <button className="flex flex-col items-center justify-center gap-3 bg-surface border border-border-light rounded-xl p-4 hover:border-purple-500 hover:text-purple-500 transition-all text-secondary">
               <Globe size={20} />
               <span className="text-xs font-semibold">Proxy Hub</span>
             </button>
             <button className="flex flex-col items-center justify-center gap-3 bg-surface border border-border-light rounded-xl p-4 hover:border-emerald-500 hover:text-emerald-500 transition-all text-secondary">
               <ShieldCheck size={20} />
               <span className="text-xs font-semibold">Analyze</span>
             </button>
           </div>
        </motion.div>

      </motion.div>
    </div>
  );
}