import { useState, useEffect } from 'react';
import { ShieldAlert, RefreshCcw, Lock, Unlock, Globe, Terminal, ChevronDown, ChevronRight, Zap, AlertTriangle, Search, Plus, Clock } from 'lucide-react';
import { toast } from 'react-toastify';
import { motion, AnimatePresence } from 'framer-motion';

const DOMAIN_CATEGORIES: Record<string, string[]> = {
  "Social Media": ["instagram.com","facebook.com","tiktok.com","twitter.com","x.com","snapchat.com","linkedin.com","pinterest.com","tumblr.com","bereal.com","threads.net","mastodon.social"],
  "Messaging": ["discord.com","telegram.org","web.whatsapp.com","signal.org","slack.com","messenger.com"],
  "Video & Streaming": ["youtube.com","netflix.com","twitch.tv","disneyplus.com","hbomax.com","primevideo.com","hulu.com","crunchyroll.com","dailymotion.com","vimeo.com"],
  "Music & Audio": ["open.spotify.com","soundcloud.com","music.apple.com","deezer.com","tidal.com"],
  "AI Tools": ["chatgpt.com","chat.openai.com","claude.ai","gemini.google.com","midjourney.com","copilot.microsoft.com","perplexity.ai","deepseek.com","poe.com","character.ai","huggingface.co"],
  "AI in Browser": ["gemini.google.com","bard.google.com","assistant.google.com","ai.google","copilot.microsoft.com","bing.com/chat","brave.com/leo","you.com","phind.com","kagi.com"],
  "Gaming": ["crazygames.com","miniclip.com","steamcommunity.com","roblox.com","epicgames.com","ea.com","poki.com","kongregate.com","itch.io","chess.com"],
  "News & Content": ["reddit.com","9gag.com","buzzfeed.com","medium.com","quora.com","imgur.com","fandom.com"],
  "Shopping": ["amazon.com","ebay.com","aliexpress.com","wish.com","etsy.com","shein.com","temu.com"],
  "VPN & Proxy": ["hide.me","protonvpn.com","nordvpn.com","windscribe.com","mullvad.net","expressvpn.com","hidemyass.com","kproxy.com","proxysite.com","hidester.com","ultrasurf.us"],
  "File Sharing": ["mega.nz","mediafire.com","zippyshare.com","1fichier.com","sendspace.com","depositfiles.com","uploaded.net","rapidgator.net"],
  "Hacking Tools": ["exploitdb.com","hackforums.net","nulled.to","cracked.io","github.com/kali-linux","offensive-security.com","packetstormsecurity.com"],
  "Crypto & Gambling": ["binance.com","coinbase.com","stake.com","bet365.com","draftkings.com","fanduel.com","betway.com","1xbet.com","betonline.ag"],
  "Trackers & Ads": ["doubleclick.net","googlesyndication.com","facebook.com/tr","connect.facebook.net","ads.twitter.com","analytics.google.com","hotjar.com","mixpanel.com"],
  "Adult Content": ["pornhub.com","onlyfans.com","xvideos.com","xhamster.com","chaturbate.com"],
  "Other": ["omegle.com","chatroulette.com"],
};

interface Props { initialTab?: 'APPS' | 'DOMAINS' | 'DYNFW'; }

export default function FirewallManager({ initialTab = 'APPS' }: Props) {
  const [activeTab, setActiveTab] = useState<'APPS' | 'DOMAINS' | 'DYNFW'>(initialTab);
  const [fwRules, setFwRules] = useState<any[]>([]);
  const [processes, setProcesses] = useState<any[]>([]);
  const [blockedDomains, setBlockedDomains] = useState<string[]>([]);
  const [threatFeed, setThreatFeed] = useState<any[]>([]);
  const [loading, setLoading] = useState(true);
  const [search, setSearch] = useState('');
  const [filterMode, setFilterMode] = useState<'ALL' | 'BLOCKED' | 'ALLOWED'>('ALL');
  const [expandedCats, setExpandedCats] = useState<Record<string, boolean>>({});
  const [blockedIPs, setBlockedIPs] = useState<Set<string>>(new Set());
  const [confirmIP, setConfirmIP] = useState<any>(null);
  const [customDomain, setCustomDomain] = useState('');
  const [dynSearch, setDynSearch] = useState('');
  const [severityFilter, setSeverityFilter] = useState<'ALL' | 'Critical' | 'High' | 'Medium'>('ALL');

  const fetchData = async () => {
    try {
      setLoading(true);
      const [resRules, resDomains, resProcs, resThreats] = await Promise.all([
        fetch('/api/firewall/rules'), fetch('/api/firewall/domains'), fetch('/api/processes'), fetch('/api/dynfw/greylist')
      ]);
      setFwRules(await resRules.json());
      setBlockedDomains(await resDomains.json());
      setProcesses(await resProcs.json());
      setThreatFeed(await resThreats.json());
    } catch {} finally { setLoading(false); }
  };
  useEffect(() => { fetchData(); }, []);

  const blockedPaths = new Set(fwRules.map((r: any) => (r.appPath || '').toLowerCase()));
  const appMap: Record<string, any> = {};
  for (const p of processes) {
    const key = (p.path || p.name || '').toLowerCase();
    if (!key || key === '[system process]' || key === 'system') continue;
    if (!appMap[key]) appMap[key] = { name: p.name, path: p.path || p.name, pid: p.pid, mem: p.memoryUsage || 0, isBlocked: blockedPaths.has(key) };
    else appMap[key].mem += p.memoryUsage || 0;
  }
  for (const r of fwRules) {
    const key = (r.appPath || '').toLowerCase();
    if (!appMap[key]) appMap[key] = { name: r.appPath.split('\\').pop() || r.appPath, path: r.appPath, pid: 0, mem: 0, isBlocked: true };
  }
  let appList = Object.values(appMap);
  if (search) appList = appList.filter(a => a.name.toLowerCase().includes(search.toLowerCase()) || a.path.toLowerCase().includes(search.toLowerCase()));
  if (filterMode === 'BLOCKED') appList = appList.filter(a => a.isBlocked);
  if (filterMode === 'ALLOWED') appList = appList.filter(a => !a.isBlocked);
  appList.sort((a, b) => {
      if (a.isBlocked !== b.isBlocked) return a.isBlocked ? -1 : 1;
      return a.name.localeCompare(b.name);
  });

  const handleBlock = async (path: string) => {
    try {
      const r = await fetch('/api/firewall/block', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ appPath: path, direction: 2 }) });
      const result = await r.json();
      if (result.success) { toast.success(`Blocked: ${path.split('\\').pop()}`, { theme: 'dark' }); fetchData(); }
      else toast.error('Block failed — ensure admin rights', { theme: 'dark' });
    } catch { toast.error('Network error', { theme: 'dark' }); }
  };

  const handleUnblock = async (path: string) => {
    try {
      const r = await fetch('/api/firewall/unblock', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ appPath: path }) });
      const result = await r.json();
      if (result.success) { toast.info(`Allowed: ${path.split('\\').pop()}`, { theme: 'dark' }); fetchData(); }
      else toast.error('Unblock failed', { theme: 'dark' });
    } catch { toast.error('Network error', { theme: 'dark' }); }
  };

  const toggleDomain = async (domain: string, isBlocked: boolean) => {
    try {
      const endpoint = isBlocked ? '/api/firewall/domains/unblock' : '/api/firewall/domains/block';
      const r = await fetch(endpoint, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ domain }) });
      const result = await r.json();
      if (result.success) { toast.info(`${isBlocked ? 'Allowed' : 'Blocked'}: ${domain}`, { theme: 'dark' }); fetchData(); }
      else toast.error('Failed — ensure admin rights', { theme: 'dark' });
    } catch { toast.error('Network error', { theme: 'dark' }); }
  };

  const addCustomDomain = async () => {
    const d = customDomain.trim().toLowerCase().replace(/^https?:\/\//, '').replace(/\/.*$/, '');
    if (!d) return;
    await toggleDomain(d, false);
    setCustomDomain('');
  };

  const handleBlockIP = async (threat: any) => {
    try {
      const r = await fetch('/api/firewall/block_ip', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ip: threat.ip, label: threat.label }) });
      const result = await r.json();
      if (result.success) { setBlockedIPs(prev => new Set([...prev, threat.ip])); toast.success(`Blocked: ${threat.label}`, { theme: 'dark' }); }
    } catch { toast.error('Network error', { theme: 'dark' }); }
    setConfirmIP(null);
  };

  const handleUnblockIP = async (threat: any) => {
    try {
      const r = await fetch('/api/firewall/unblock_ip', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ip: threat.ip, label: threat.label }) });
      const result = await r.json();
      if (result.success) { setBlockedIPs(prev => { const s = new Set(prev); s.delete(threat.ip); return s; }); toast.info(`Allowed: ${threat.label}`, { theme: 'dark' }); }
    } catch { toast.error('Network error', { theme: 'dark' }); }
  };

  const toggleCat = (cat: string) => setExpandedCats(prev => ({ ...prev, [cat]: !prev[cat] }));
  const blockedCount = appList.filter(a => a.isBlocked).length;

  const filteredThreats = threatFeed.filter((t: any) => {
    if (severityFilter !== 'ALL' && t.severity !== severityFilter) return false;
    if (dynSearch && !t.label.toLowerCase().includes(dynSearch.toLowerCase()) && !t.ip.includes(dynSearch)) return false;
    return true;
  });

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', height: '100%' }}>
      <div className="section-header" style={{ marginBottom: 0 }}>
        <h1 className="section-title"><ShieldAlert size={18} color="var(--accent-color)" /> Firewall Control</h1>
        <button className="btn btn-secondary" onClick={fetchData}><RefreshCcw size={14} /> Refresh</button>
      </div>

      <div style={{ display: 'flex', background: 'var(--border-light)', borderRadius: '8px', padding: '0.2rem', alignSelf: 'flex-start' }}>
        <button className={`tab-btn ${activeTab === 'APPS' ? 'active' : ''}`} onClick={() => setActiveTab('APPS')} style={{ background: activeTab === 'APPS' ? 'var(--bg-panel)' : 'transparent', border: 'none', borderRadius: '6px', padding: '0.4rem 1rem', fontSize: '0.75rem', color: activeTab === 'APPS' ? 'var(--text-primary)' : 'var(--text-secondary)', cursor: 'pointer', transition: '0.2s', fontWeight: activeTab === 'APPS' ? 600 : 500, boxShadow: activeTab === 'APPS' ? '0 2px 8px rgba(0,0,0,0.1)' : 'none' }}>
          Applications ({appList.length})
        </button>
        <button className={`tab-btn ${activeTab === 'DOMAINS' ? 'active' : ''}`} onClick={() => setActiveTab('DOMAINS')} style={{ background: activeTab === 'DOMAINS' ? 'var(--bg-panel)' : 'transparent', border: 'none', borderRadius: '6px', padding: '0.4rem 1rem', fontSize: '0.75rem', color: activeTab === 'DOMAINS' ? 'var(--text-primary)' : 'var(--text-secondary)', cursor: 'pointer', transition: '0.2s', fontWeight: activeTab === 'DOMAINS' ? 600 : 500, boxShadow: activeTab === 'DOMAINS' ? '0 2px 8px rgba(0,0,0,0.1)' : 'none' }}>
          Web Filter
        </button>
        <button className={`tab-btn ${activeTab === 'DYNFW' ? 'active' : ''}`} onClick={() => setActiveTab('DYNFW')} style={{ background: activeTab === 'DYNFW' ? 'var(--bg-panel)' : 'transparent', border: 'none', borderRadius: '6px', padding: '0.4rem 1rem', fontSize: '0.75rem', color: activeTab === 'DYNFW' ? 'var(--text-primary)' : 'var(--text-secondary)', cursor: 'pointer', transition: '0.2s', fontWeight: activeTab === 'DYNFW' ? 600 : 500, boxShadow: activeTab === 'DYNFW' ? '0 2px 8px rgba(0,0,0,0.1)' : 'none' }}>
          Threat Intel
        </button>
      </div>

      {/* ─── APPS TAB (Shortcuts Style) ─── */}
      {activeTab === 'APPS' && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', flex: 1, overflow: 'hidden' }}>
          <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap', alignItems: 'center' }}>
            <div style={{ flex: '1 1 240px', position: 'relative' }}>
              <Search size={14} style={{ position: 'absolute', left: '0.8rem', top: '50%', transform: 'translateY(-50%)', color: 'var(--text-muted)' }} />
              <input type="text" placeholder="Search applications..." value={search} onChange={e => setSearch(e.target.value)} style={{ width: '100%', paddingLeft: '2.2rem', height: '36px', fontSize: '0.8rem', borderRadius: '10px' }} />
            </div>
            <div style={{ display: 'flex', background: 'var(--border-light)', borderRadius: '8px', padding: '0.2rem' }}>
              {(['ALL', 'BLOCKED', 'ALLOWED'] as const).map(m => (
                <button key={m} onClick={() => setFilterMode(m)} style={{ background: filterMode === m ? 'var(--bg-panel)' : 'transparent', border: 'none', borderRadius: '6px', padding: '0.3rem 0.8rem', fontSize: '0.7rem', color: filterMode === m ? 'var(--text-primary)' : 'var(--text-secondary)', cursor: 'pointer', transition: '0.2s', fontWeight: filterMode === m ? 600 : 500 }}>
                  {m === 'BLOCKED' ? `Blocked (${blockedCount})` : m === 'ALLOWED' ? 'Allowed' : 'All'}
                </button>
              ))}
            </div>
          </div>
          
          <div className="glass-panel" style={{ flex: 1, overflow: 'auto', padding: '1rem', display: 'flex', flexDirection: 'column', gap: '0.5rem' }}>
            {loading ? (
              <div style={{ padding: '2rem', textAlign: 'center', color: 'var(--text-muted)' }}>Scanning processes...</div>
            ) : appList.length === 0 ? (
              <div style={{ padding: '2rem', textAlign: 'center', color: 'var(--text-muted)' }}>No applications found.</div>
            ) : (
              appList.map((app, i) => (
                <motion.div key={i} layout initial={{ opacity: 0, y: 5 }} animate={{ opacity: 1, y: 0 }} className="shortcut-card" style={{
                    display: 'flex', alignItems: 'center', justifyContent: 'space-between', padding: '0.75rem 1.25rem',
                    background: 'var(--bg-main)', border: `1px solid ${app.isBlocked ? 'var(--danger-glow)' : 'var(--border-light)'}`,
                    borderRadius: '12px', transition: '0.2s'
                }}>
                  <div style={{ display: 'flex', alignItems: 'center', gap: '1rem', overflow: 'hidden' }}>
                    <div style={{ width: '36px', height: '36px', borderRadius: '10px', background: app.isBlocked ? 'var(--danger-glow)' : 'var(--border-light)', display: 'flex', alignItems: 'center', justifyContent: 'center', flexShrink: 0 }}>
                      <Terminal size={18} color={app.isBlocked ? 'var(--danger-color)' : 'var(--text-secondary)'} />
                    </div>
                    <div style={{ overflow: 'hidden' }}>
                      <div style={{ fontSize: '0.85rem', fontWeight: 600, color: 'var(--text-primary)', whiteSpace: 'nowrap', overflow: 'hidden', textOverflow: 'ellipsis' }}>
                        If <span style={{ color: 'var(--accent-color)' }}>{app.name}</span> attempts network access
                      </div>
                      <div style={{ fontSize: '0.65rem', color: 'var(--text-muted)', marginTop: '0.1rem', fontFamily: 'JetBrains Mono', whiteSpace: 'nowrap', overflow: 'hidden', textOverflow: 'ellipsis' }}>
                        {app.path}
                      </div>
                    </div>
                  </div>
                  
                  <div style={{ display: 'flex', alignItems: 'center', gap: '1rem', flexShrink: 0 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: '0.4rem', fontSize: '0.75rem', fontWeight: 600, color: app.isBlocked ? 'var(--danger-color)' : 'var(--success-color)' }}>
                      {app.isBlocked ? <><Lock size={12} /> Block Traffic</> : <><Unlock size={12} /> Allow Traffic</>}
                    </div>
                    <label className="toggle-switch">
                      <input type="checkbox" checked={app.isBlocked} onChange={() => app.isBlocked ? handleUnblock(app.path) : handleBlock(app.path)} />
                      <div className="toggle-track" style={{ borderColor: app.isBlocked ? 'var(--danger-color)' : 'var(--border-color)', background: app.isBlocked ? 'var(--danger-glow)' : 'rgba(255,255,255,0.08)' }}>
                        <div className="toggle-thumb" style={{ background: app.isBlocked ? 'var(--danger-color)' : '#f1f5f9' }} />
                      </div>
                    </label>
                  </div>
                </motion.div>
              ))
            )}
          </div>
        </div>
      )}

      {/* ─── DOMAINS TAB ─── */}
      {activeTab === 'DOMAINS' && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', flex: 1, overflow: 'hidden' }}>
          <div style={{ display: 'flex', gap: '0.5rem', flexShrink: 0 }}>
            <input type="text" placeholder="Add custom domain (e.g. example.com)" value={customDomain}
              onChange={e => setCustomDomain(e.target.value)}
              onKeyDown={e => e.key === 'Enter' && addCustomDomain()}
              style={{ flex: 1, height: '36px', fontSize: '0.8rem', borderRadius: '10px' }} />
            <button className="btn btn-primary" onClick={addCustomDomain} style={{ whiteSpace: 'nowrap', borderRadius: '10px' }}><Plus size={14} /> Block</button>
          </div>
          <div style={{ color: 'var(--text-secondary)', fontSize: '0.75rem', display: 'flex', justifyContent: 'space-between', alignItems: 'center', background: 'var(--bg-main)', padding: '0.75rem 1rem', borderRadius: '10px', border: '1px solid var(--border-light)' }}>
            <span style={{ maxWidth: '70%', lineHeight: 1.4 }}>
              <strong style={{ color: 'var(--accent-color)' }}>Network-wide Sinkhole (Port 53).</strong><br />
              Blocks domains locally. For whole network, turn on Windows <strong style={{ color: 'var(--text-primary)' }}>Mobile Hotspot</strong>.
            </span>
            <div style={{ display: 'flex', alignItems: 'center', gap: '0.4rem', background: 'rgba(245,158,11,0.1)', padding: '0.3rem 0.6rem', borderRadius: '8px', color: 'var(--warning-color)' }}>
              <Clock size={12} /> <span style={{ fontSize: '0.65rem', fontWeight: 600 }}>ACTIVE (08:00–16:00)</span>
            </div>
          </div>
          
          <div className="glass-panel" style={{ flex: 1, overflow: 'auto', padding: '1rem', display: 'flex', flexDirection: 'column', gap: '0.5rem' }}>
          {Object.entries(DOMAIN_CATEGORIES).map(([category, domains]) => {
            const isExpanded = expandedCats[category] !== false;
            const catBlocked = domains.filter(d => blockedDomains.includes(d)).length;
            return (
              <div key={category} style={{ background: 'var(--bg-main)', border: '1px solid var(--border-light)', borderRadius: '12px', overflow: 'hidden' }}>
                <button onClick={() => toggleCat(category)} style={{
                  width: '100%', display: 'flex', alignItems: 'center', gap: '0.5rem',
                  padding: '0.8rem 1rem', background: 'transparent', border: 'none', borderBottom: isExpanded ? '1px solid var(--border-light)' : 'none',
                  color: 'var(--text-primary)', cursor: 'pointer', fontSize: '0.85rem', fontWeight: 600
                }}>
                  {isExpanded ? <ChevronDown size={14} color="var(--text-muted)" /> : <ChevronRight size={14} color="var(--text-muted)" />}
                  {category}
                  <span style={{ marginLeft: 'auto', fontSize: '0.7rem', color: 'var(--text-secondary)', fontWeight: 500 }}>
                    {catBlocked > 0 && <span style={{ color: 'var(--danger-color)' }}>{catBlocked} blocked / </span>}{domains.length}
                  </span>
                </button>
                <AnimatePresence>
                  {isExpanded && (
                    <motion.div initial={{ height: 0 }} animate={{ height: 'auto' }} exit={{ height: 0 }} style={{ overflow: 'hidden' }}>
                      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fill, minmax(160px, 1fr))', gap: '0.5rem', padding: '1rem' }}>
                        {domains.map(domain => {
                          const isBlocked = blockedDomains.includes(domain);
                          return (
                            <button key={domain} onClick={() => toggleDomain(domain, isBlocked)} style={{
                              padding: '0.5rem 0.6rem', background: isBlocked ? 'var(--danger-glow)' : 'var(--border-light)',
                              border: `1px solid ${isBlocked ? 'rgba(255,69,58,0.3)' : 'transparent'}`,
                              borderRadius: '8px', cursor: 'pointer', display: 'flex', alignItems: 'center', gap: '0.4rem',
                              color: isBlocked ? 'var(--danger-color)' : 'var(--text-secondary)',
                              fontFamily: 'JetBrains Mono', fontSize: '0.7rem', fontWeight: 500, transition: 'all 0.15s'
                            }}>
                              {isBlocked ? <Lock size={10} /> : <Globe size={10} />}
                              {domain.replace('www.', '')}
                            </button>
                          );
                        })}
                      </div>
                    </motion.div>
                  )}
                </AnimatePresence>
              </div>
            );
          })}
          </div>
        </div>
      )}

      {/* ─── DYNFW TAB ─── */}
      {activeTab === 'DYNFW' && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', flex: 1, overflow: 'hidden' }}>
          <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap', alignItems: 'center' }}>
            <div style={{ flex: '1 1 220px', position: 'relative' }}>
              <Search size={14} style={{ position: 'absolute', left: '0.8rem', top: '50%', transform: 'translateY(-50%)', color: 'var(--text-muted)' }} />
              <input type="text" placeholder="Search Intel feeds..." value={dynSearch} onChange={e => setDynSearch(e.target.value)} style={{ width: '100%', paddingLeft: '2.2rem', height: '36px', fontSize: '0.8rem', borderRadius: '10px' }} />
            </div>
            <div style={{ display: 'flex', background: 'var(--border-light)', borderRadius: '8px', padding: '0.2rem' }}>
              {(['ALL', 'Critical', 'High', 'Medium'] as const).map(s => (
                <button key={s} onClick={() => setSeverityFilter(s)} style={{ background: severityFilter === s ? 'var(--bg-panel)' : 'transparent', border: 'none', borderRadius: '6px', padding: '0.3rem 0.8rem', fontSize: '0.7rem', color: severityFilter === s ? 'var(--text-primary)' : 'var(--text-secondary)', cursor: 'pointer', transition: '0.2s', fontWeight: severityFilter === s ? 600 : 500 }}>
                  {s}
                </button>
              ))}
            </div>
          </div>
          
          <div className="glass-panel" style={{ flex: 1, overflow: 'auto', padding: '0' }}>
            <table className="data-table">
              <thead style={{ position: 'sticky', top: 0, background: 'var(--bg-panel)', backdropFilter: 'blur(20px)', zIndex: 1 }}>
                <tr><th style={{ padding: '1rem' }}>IP Address</th><th>Classification</th><th>Severity</th><th>Source Feed</th><th style={{ textAlign: 'right', paddingRight: '1rem' }}>Action</th></tr>
              </thead>
              <tbody>
                {filteredThreats.map((threat, i) => {
                  const isBlocked = blockedIPs.has(threat.ip);
                  const sevStr = typeof threat.severity === 'number'
                    ? (threat.severity >= 3 ? 'Critical' : threat.severity >= 2 ? 'High' : threat.severity >= 1 ? 'Medium' : 'Low')
                    : String(threat.severity ?? 'Low');
                  return (
                    <tr key={i} style={{ borderBottom: '1px solid var(--border-light)' }}>
                      <td style={{ padding: '1rem', fontFamily: 'JetBrains Mono', fontWeight: 600, fontSize: '0.75rem', color: 'var(--text-primary)' }}>{threat.ip}</td>
                      <td style={{ fontSize: '0.75rem', color: 'var(--text-secondary)' }}>{threat.label}</td>
                      <td>
                        <span className={`badge ${sevStr === 'Critical' ? 'badge-danger' : sevStr === 'High' ? 'badge-warning' : 'badge-info'}`}>
                          {sevStr}
                        </span>
                      </td>
                      <td style={{ fontSize: '0.7rem', color: 'var(--text-muted)' }}>{threat.source ?? '—'}</td>
                      <td style={{ textAlign: 'right', paddingRight: '1rem' }}>
                        {isBlocked
                          ? <button className="btn" onClick={() => handleUnblockIP(threat)} style={{ background: 'var(--success-glow)', color: 'var(--success-color)', border: '1px solid rgba(50,215,75,0.3)', padding: '0.3rem 0.6rem', fontSize: '0.7rem' }}><Unlock size={12} /> Allow</button>
                          : <button className="btn btn-danger" onClick={() => setConfirmIP(threat)} style={{ padding: '0.3rem 0.6rem', fontSize: '0.7rem' }}><Lock size={12} /> Block IP</button>
                        }
                      </td>
                    </tr>
                  );
                })}
              </tbody>
            </table>
          </div>
        </div>
      )}

      {/* Confirm Modal */}
      {confirmIP && (
        <div className="modal-overlay" onClick={() => setConfirmIP(null)}>
          <motion.div initial={{ opacity: 0, scale: 0.95 }} animate={{ opacity: 1, scale: 1 }} onClick={e => e.stopPropagation()} className="glass-panel" style={{ width: '420px', maxWidth: '90vw', padding: '1.5rem', border: '1px solid var(--danger-color)', boxShadow: '0 24px 64px rgba(0,0,0,0.5)' }}>
            <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', marginBottom: '1rem', color: 'var(--danger-color)' }}>
              <AlertTriangle size={20} />
              <h2 style={{ fontSize: '1rem', fontWeight: 600 }}>Confirm Block Rule</h2>
            </div>
            <p style={{ color: 'var(--text-secondary)', fontSize: '0.8rem', lineHeight: 1.5, marginBottom: '1rem' }}>
              Are you sure you want to block all network traffic to/from <strong style={{ color: 'var(--text-primary)', fontFamily: 'JetBrains Mono' }}>{confirmIP.ip}</strong>?
            </p>
            <div style={{ background: 'var(--bg-main)', padding: '0.75rem', borderRadius: '8px', marginBottom: '1.5rem', fontSize: '0.75rem', border: '1px solid var(--border-light)' }}>
              <div style={{ marginBottom: '0.3rem' }}><span style={{ color: 'var(--text-muted)' }}>Threat:</span> <span style={{ color: 'var(--danger-color)', fontWeight: 500 }}>{confirmIP.label}</span></div>
              <div><span style={{ color: 'var(--text-muted)' }}>Source:</span> {confirmIP.source}</div>
            </div>
            <div style={{ display: 'flex', justifyContent: 'flex-end', gap: '0.75rem' }}>
              <button className="btn btn-secondary" onClick={() => setConfirmIP(null)}>Cancel</button>
              <button className="btn btn-danger" onClick={() => handleBlockIP(confirmIP)}><Lock size={14} /> Enforce Block</button>
            </div>
          </motion.div>
        </div>
      )}
    </div>
  );
}
