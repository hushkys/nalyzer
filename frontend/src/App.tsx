import { useState, useEffect, useCallback, useReducer } from 'react';
import { ToastContainer, toast } from 'react-toastify';
import 'react-toastify/dist/ReactToastify.css';
import { useKeyboardShortcuts } from './hooks/useKeyboardShortcuts';
import { Command } from 'cmdk';
import { motion, AnimatePresence } from 'framer-motion';

import { X, Minus, Square, LayoutDashboard, Shield, ShieldAlert, Activity, FileText, Search, Settings, RadioReceiver, ShieldHalf, Monitor, ActivitySquare, TerminalSquare, SearchIcon, ChevronLeft, ChevronRight, RefreshCw } from 'lucide-react';

import ProcessList from './components/ProcessList';
import NetworkList from './components/NetworkList';
import Dashboard from './components/Dashboard';
import IncidentsList from './components/IncidentsList';
import LogViewer from './components/LogViewer';
import SecurityPosture from './components/SecurityPosture';
import FirewallManager from './components/FirewallManager';
import SettingsPage from './components/SettingsPage.tsx';
import MonitoringView from './components/MonitoringView.tsx';
import AntivirusView from './components/AntivirusView.tsx';
import NetworkTools from './components/NetworkTools.tsx';
import RemoteViewer from './components/RemoteViewer.tsx';

type NavItem =
  | { section: string }
  | { id: string; label: string; icon: React.ReactNode; danger?: boolean; accent?: boolean; badge?: number };

const NAV_ITEMS: NavItem[] = [
  { section: 'Overview' },
  { id: 'dashboard', label: 'Dashboard', icon: <LayoutDashboard size={16} /> },
  { section: 'Inspection' },
  { id: 'processes', label: 'Processes', icon: <ActivitySquare size={16} /> },
  { id: 'network', label: 'Connections', icon: <RadioReceiver size={16} /> },
  { id: 'nettools', label: 'Network Tools', icon: <TerminalSquare size={16} /> },
  { section: 'Defense' },
  { id: 'posture', label: 'Posture & Fixes', icon: <Shield size={16} />, accent: true },
  { id: 'firewall', label: 'Firewall', icon: <ShieldHalf size={16} /> },
  { id: 'incidents', label: 'Threat Alerts', icon: <ShieldAlert size={16} />, danger: true },
  { id: 'antivirus', label: 'Antivirus', icon: <Search size={16} /> },
  { section: 'Monitoring' },
  { id: 'monitoring', label: 'System Health', icon: <Activity size={16} /> },
  { section: 'SIEM & Logs' },
  { id: 'logs', label: 'SIEM Explorer', icon: <FileText size={16} /> },
  { section: 'Remote Access' },
  { id: 'remote', label: 'Remote Desktop', icon: <Monitor size={16} /> },
  { section: 'Settings' },
  { id: 'settings', label: 'Settings', icon: <Settings size={16} /> },
];

type NavState = { stack: string[]; idx: number };

function navReducer(state: NavState, action: { type: 'GO' | 'BACK' | 'FWD'; tab?: string }): NavState {
  switch (action.type) {
    case 'GO': {
      const tab = action.tab!;
      const base = state.stack.slice(0, state.idx + 1);
      if (base[base.length - 1] === tab) return state;
      return { stack: [...base, tab], idx: base.length };
    }
    case 'BACK':
      if (state.idx <= 0) return state;
      return { ...state, idx: state.idx - 1 };
    case 'FWD':
      if (state.idx >= state.stack.length - 1) return state;
      return { ...state, idx: state.idx + 1 };
    default:
      return state;
  }
}

export default function App() {
  const [nav, dispatchNav] = useReducer(navReducer, { stack: ['dashboard'], idx: 0 });
  const activeTab = nav.stack[nav.idx];
  const [lastIncidentId, setLastIncidentId] = useState(0);
  const [incidentCount, setIncidentCount] = useState(0);
  const [sidebarCollapsed, setSidebarCollapsed] = useState(false);
  const [protectionEnabled, setProtectionEnabled] = useState(true);
  const [theme, setTheme] = useState('dark');
  const [accentColor, setAccentColor] = useState('#007aff');
  const [searchQuery, setSearchQuery] = useState('');
  const [isMaximized, setIsMaximized] = useState(false);
  const [cmdkOpen, setCmdkOpen] = useState(false);

  const navigateTo = useCallback((id: string) => {
    dispatchNav({ type: 'GO', tab: id });
    setSearchQuery('');
    setCmdkOpen(false);
  }, []);

  const goBack = useCallback(() => dispatchNav({ type: 'BACK' }), []);
  const goForward = useCallback(() => dispatchNav({ type: 'FWD' }), []);

  useKeyboardShortcuts([
    { key: 'k', ctrl: true, action: () => setCmdkOpen(o => !o) },
    { key: 'l', ctrl: true, action: () => navigateTo('logs') },
    { key: 'd', ctrl: true, action: () => navigateTo('dashboard') },
    { key: 's', ctrl: true, action: () => navigateTo('settings') },
    { key: 'ArrowLeft', alt: true, action: goBack },
    { key: 'ArrowRight', alt: true, action: goForward },
  ]);

  useEffect(() => {
    const handleKeyDown = (e: KeyboardEvent) => {
      if (e.key === 'k' && (e.metaKey || e.ctrlKey)) {
        e.preventDefault();
        setCmdkOpen((open) => !open);
      }
    };
    document.addEventListener('keydown', handleKeyDown);
    return () => document.removeEventListener('keydown', handleKeyDown);
  }, []);

  useEffect(() => {
    fetch('/api/system/status')
      .then(r => r.json())
      .then(d => setProtectionEnabled(d.protection_enabled))
      .catch(() => {});

    fetch('/api/settings')
      .then(r => r.json())
      .then(d => { if (d.accent_color) setAccentColor(d.accent_color); })
      .catch(() => {});
  }, []);

  useEffect(() => {
    document.documentElement.setAttribute('data-theme', theme);
    document.documentElement.style.setProperty('--accent-blue', accentColor);
  }, [theme, accentColor]);

  useEffect(() => {
    const checkIncidents = async () => {
      try {
        const res = await fetch('/api/incidents');
        const data = await res.json();
        setIncidentCount(data.length);
        if (data.length > 0) {
          const latest = data[0];
          if (latest.id > lastIncidentId) {
            if (lastIncidentId !== 0) {
              toast.error(`Threat: ${latest.message}`, {
                autoClose: 6000, theme: theme === 'dark' ? 'dark' : 'light',
                style: { fontFamily: 'JetBrains Mono, monospace', fontSize: '0.8rem', borderRadius: '12px' }
              });
            }
            setLastIncidentId(latest.id);
          }
        }
      } catch {}
    };
    checkIncidents();
    const intv = setInterval(checkIncidents, 3000);
    return () => clearInterval(intv);
  }, [lastIncidentId, theme]);

  const q = searchQuery.trim().toLowerCase();
  const filteredNav = q
    ? NAV_ITEMS.filter((item): item is Extract<NavItem, { id: string; label: string; icon: React.ReactNode }> => 'id' in item && item.label.toLowerCase().includes(q))
    : NAV_ITEMS;

  const activeTabLabel =
    NAV_ITEMS.find((i): i is { id: string; label: string; icon: React.ReactNode } => 'id' in i && (i as { id: string }).id === activeTab)?.label ??
    activeTab;

  return (
    <div className="flex w-full h-screen overflow-hidden text-primary bg-surface font-sans">
      {/* Spotlight CMD+K */}
      {cmdkOpen && (
        <div className="fixed inset-0 z-[10000] flex items-start justify-center pt-[20vh] bg-slate-900/50 dark:bg-black/50" onClick={() => setCmdkOpen(false)}>
          <Command onClick={e => e.stopPropagation()} className="w-full max-w-2xl bg-panel border border-border shadow-xl rounded-xl overflow-hidden">
            <div className="flex items-center px-4 border-b border-border-light">
              <SearchIcon size={18} className="text-muted" />
              <Command.Input placeholder="Search settings, actions, or tools..." autoFocus className="flex-1 bg-transparent border-none focus:ring-0 text-lg py-4 px-3 text-primary outline-none" />
            </div>
            <Command.List className="max-h-[300px] overflow-auto p-2">
              <Command.Empty className="p-4 text-center text-secondary text-sm">No results found.</Command.Empty>
              <Command.Group heading="Navigation" className="text-xs font-semibold text-muted px-2 py-1 uppercase tracking-wider">
                {NAV_ITEMS.filter(i => 'id' in i).map(item => {
                  const nav = item as { id: string; label: string; icon: React.ReactNode };
                  return (
                    <Command.Item key={nav.id} onSelect={() => navigateTo(nav.id)} className="flex items-center gap-3 px-3 py-2.5 rounded-lg text-[14px] cursor-pointer aria-selected:bg-accent aria-selected:text-white text-secondary transition-colors">
                      {nav.icon}
                      {nav.label}
                    </Command.Item>
                  );
                })}
              </Command.Group>
            </Command.List>
          </Command>
        </div>
      )}

      {/* Mac Titlebar */}
      <div className="mac-titlebar">
        <div className="flex-1 flex items-center pl-4 h-full gap-2">
          <div className="w-3 h-3 rounded-full bg-[#ff5f56] hover:brightness-110 active:brightness-90 border border-black/10 cursor-pointer" style={{ WebkitAppRegion: 'no-drag' } as any} onClick={() => window.close()} />
          <div className="w-3 h-3 rounded-full bg-[#ffbd2e] hover:brightness-110 active:brightness-90 border border-black/10 cursor-pointer" style={{ WebkitAppRegion: 'no-drag' } as any} onClick={() => window.minimize?.()} />
          <div className="w-3 h-3 rounded-full bg-[#27c93f] hover:brightness-110 active:brightness-90 border border-black/10 cursor-pointer" style={{ WebkitAppRegion: 'no-drag' } as any} onClick={() => setIsMaximized(!isMaximized)} />
        </div>
        <div className="text-[13px] font-medium text-primary tracking-tight opacity-80">Nalyzer+ Security Center</div>
        <div className="flex-1" />
      </div>

      <ToastContainer position="bottom-right" toastStyle={{ borderRadius: '12px', background: 'var(--bg-panel)', backdropFilter: 'blur(20px)', border: '1px solid var(--border-color)', color: 'var(--text-primary)' }} />

      {!protectionEnabled && (
        <div className="fixed top-[var(--titlebar-h)] left-0 right-0 z-[9000] text-center bg-status-critical text-white py-1 text-xs font-semibold uppercase tracking-wider pointer-events-none">
          Protection Disabled
        </div>
      )}

      {/* Sidebar */}
      <aside 
        className="flex flex-col border-r border-border bg-panel transition-all duration-300 ease-out z-10 pt-[var(--titlebar-h)] relative group"
        style={{ width: sidebarCollapsed ? 'var(--sidebar-collapsed-w)' : 'var(--sidebar-w)' }}
      >
        {/* Toggle Button */}
        <button 
          onClick={() => setSidebarCollapsed(!sidebarCollapsed)}
          className="absolute -right-3 top-[calc(var(--titlebar-h)+20px)] w-6 h-6 bg-surface border border-border rounded-full flex items-center justify-center shadow-sm opacity-0 group-hover:opacity-100 transition-opacity z-20 hover:bg-border-light text-secondary"
        >
          {sidebarCollapsed ? <ChevronRight size={12} /> : <ChevronLeft size={12} />}
        </button>

        <div className={`px-4 pt-4 pb-2 transition-opacity duration-200 ${sidebarCollapsed ? 'opacity-0 h-0 p-0 overflow-hidden' : 'opacity-100'}`}>
          <div className="relative">
            <Search size={14} className="absolute left-2.5 top-1/2 -translate-y-1/2 text-muted" />
            <input
              type="text"
              placeholder="Search"
              value={searchQuery}
              onChange={e => setSearchQuery(e.target.value)}
              className="w-full bg-border-light border border-transparent rounded-[8px] pl-8 pr-3 py-1.5 text-[13px] text-primary focus:bg-white dark:focus:bg-black/20 focus:border-accent focus:ring-1 focus:ring-accent/50 outline-none transition-all placeholder-muted"
            />
          </div>
        </div>

        <nav className="flex-1 overflow-y-auto px-2 py-2 flex flex-col gap-0.5">
          {filteredNav.map((item, i) => {
            if ('section' in item && !('id' in item)) {
              if (sidebarCollapsed) return <div key={i} className="h-px bg-border-light my-2 mx-2" />;
              return <div key={i} className="text-[11px] font-semibold text-muted uppercase tracking-wider mt-4 mb-1 mx-3">{item.section}</div>;
            }
            
            const nav = item as { id: string; label: string; icon: React.ReactNode; danger?: boolean; accent?: boolean; badge?: number };
            const isActive = activeTab === nav.id;
            const badge = nav.id === 'incidents' ? incidentCount : nav.badge;

            return (
              <button
                key={nav.id}
                onClick={() => navigateTo(nav.id)}
                title={sidebarCollapsed ? nav.label : undefined}
                className={`w-full flex items-center gap-3 px-2.5 py-1.5 rounded-[8px] text-[13px] font-medium transition-colors relative outline-none focus-visible:ring-2 focus-visible:ring-accent
                  ${isActive 
                    ? (nav.danger ? 'bg-status-critical text-white' : 'bg-accent text-white shadow-sm') 
                    : 'text-secondary hover:bg-black/5 dark:hover:bg-white/5 hover:text-primary'}
                `}
              >
                <span className={`flex-shrink-0 ${isActive ? 'text-white' : (nav.danger ? 'text-status-critical' : nav.accent ? 'text-accent' : 'text-muted')}`}>
                  {nav.icon}
                </span>
                
                <AnimatePresence>
                  {!sidebarCollapsed && (
                    <motion.span 
                      initial={{ opacity: 0, width: 0 }} 
                      animate={{ opacity: 1, width: 'auto' }} 
                      exit={{ opacity: 0, width: 0 }}
                      className="whitespace-nowrap overflow-hidden"
                    >
                      {nav.label}
                    </motion.span>
                  )}
                </AnimatePresence>

                {!sidebarCollapsed && badge != null && badge > 0 && (
                  <span className={`ml-auto px-1.5 py-0.5 rounded-full text-[10px] font-bold ${isActive ? 'bg-white/20 text-white' : 'bg-status-critical/15 text-status-critical'}`}>
                    {badge > 99 ? '99+' : badge}
                  </span>
                )}
                {sidebarCollapsed && badge != null && badge > 0 && (
                  <span className="absolute top-1.5 right-1.5 w-2 h-2 rounded-full bg-status-critical shadow-sm" />
                )}
              </button>
            );
          })}
        </nav>

        <div className={`p-4 border-t border-border-light flex items-center gap-3 transition-opacity ${sidebarCollapsed ? 'justify-center px-0' : ''}`}>
          <div className="relative flex-shrink-0">
            <div className="w-8 h-8 rounded-[10px] bg-gradient-to-br from-accent to-indigo-500 flex items-center justify-center text-white font-bold text-xs shadow-md">
              N+
            </div>
            <div className={`absolute -bottom-1 -right-1 w-3.5 h-3.5 rounded-full border-2 border-panel ${protectionEnabled ? 'bg-status-success' : 'bg-status-critical'}`} />
          </div>
          {!sidebarCollapsed && (
            <div className="flex flex-col items-start overflow-hidden">
              <span className="text-[13px] font-semibold text-primary truncate w-full">Nalyzer+ Engine</span>
              <span className="text-[11px] text-muted truncate w-full">{protectionEnabled ? 'Monitoring Active' : 'Protection Disabled'}</span>
            </div>
          )}
        </div>
      </aside>

      {/* Main Content Area */}
      <main className="flex-1 flex flex-col min-w-0 relative pt-[var(--titlebar-h)]">
        {/* Top Header */}
        <header className="h-[52px] flex items-center justify-between px-6 border-b border-border bg-panel shrink-0">
          <div className="flex items-center gap-4">
            <div className="flex items-center gap-1">
              <button disabled={nav.idx <= 0} onClick={goBack} className="w-7 h-7 rounded-md flex items-center justify-center text-muted hover:text-primary hover:bg-black/5 dark:hover:bg-white/5 disabled:opacity-30 transition-colors">
                <ChevronLeft size={16} />
              </button>
              <button disabled={nav.idx >= nav.stack.length - 1} onClick={goForward} className="w-7 h-7 rounded-md flex items-center justify-center text-muted hover:text-primary hover:bg-black/5 dark:hover:bg-white/5 disabled:opacity-30 transition-colors">
                <ChevronRight size={16} />
              </button>
            </div>
            <h1 className="text-lg font-semibold text-primary tracking-tight">{activeTabLabel}</h1>
          </div>
          <button className="w-7 h-7 rounded-md flex items-center justify-center text-muted hover:text-primary hover:bg-black/5 dark:hover:bg-white/5 transition-colors" onClick={() => window.location.reload()} title="Refresh UI">
            <RefreshCw size={14} />
          </button>
        </header>

        {/* Scrollable Content */}
        <div className="flex-1 overflow-y-auto overflow-x-hidden p-6 relative">
          <AnimatePresence mode="wait">
            <motion.div
              key={activeTab}
              initial={{ opacity: 0, y: 10, scale: 0.99 }}
              animate={{ opacity: 1, y: 0, scale: 1 }}
              exit={{ opacity: 0, y: -10, scale: 1.01 }}
              transition={{ duration: 0.2, ease: "easeOut" }}
              className="w-full max-w-7xl mx-auto h-full flex flex-col"
            >
              {activeTab === 'dashboard' && <Dashboard protectionEnabled={protectionEnabled} />}
              {activeTab === 'processes' && <ProcessList />}
              {activeTab === 'network' && <NetworkList />}
              {activeTab === 'nettools' && <NetworkTools />}
              {activeTab === 'logs' && <LogViewer />}
              {activeTab === 'incidents' && <IncidentsList />}
              {activeTab === 'posture' && <SecurityPosture />}
              {activeTab === 'firewall' && <FirewallManager />}
              {activeTab === 'antivirus' && <AntivirusView />}
              {activeTab === 'monitoring' && <MonitoringView />}
              {activeTab === 'remote' && <RemoteViewer />}
              {activeTab === 'settings' && (
                <SettingsPage
                  onThemeChange={setTheme}
                  onAccentChange={setAccentColor}
                  onProtectionChange={setProtectionEnabled}
                />
              )}
            </motion.div>
          </AnimatePresence>
        </div>
      </main>
    </div>
  );
}