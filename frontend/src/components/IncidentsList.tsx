import { useState, useEffect } from 'react';
import { RefreshCcw, ShieldCheck, ShieldAlert, CheckCircle, Zap } from 'lucide-react';
import { toast } from 'react-toastify';

export default function IncidentsList() {
  const [incidents, setIncidents] = useState<any[]>([]);
  const [loading, setLoading] = useState(true);

  const fetchIncidents = async () => {
    try {
      const res = await fetch('/api/incidents');
      const data = await res.json();
      setIncidents(data);
    } catch {
      console.error("Failed fetching incidents");
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    fetchIncidents();
    const intv = setInterval(fetchIncidents, 5000);
    return () => clearInterval(intv);
  }, []);

  const getSolution = (msg: string) => {
    if (msg.includes('VPN') || msg.includes('Exposed')) return "Connect to a Secure VPN or proxy ASAP.";
    if (msg.includes('Process')) return "Block this application in the Firewall Manager.";
    if (msg.includes('Firewall')) return "Navigate to Security Posture and Enable Firewall.";
    return "Check processes and isolate suspicious activity.";
  };

  const resolveIncident = async (id: number) => {
    toast.success('Incident marked as RESOLVED.', { theme: 'dark' });
    setIncidents(prev => prev.filter(i => i.id !== id));
  };

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem', height: '100%' }}>
      <div className="section-header">
        <h2 className="section-title">
          <ShieldAlert size={18} color="var(--danger-color)" /> Threat Alerts
        </h2>
        <button className="btn btn-secondary" onClick={fetchIncidents}>
           <RefreshCcw size={14}/> Sync Alerts
        </button>
      </div>

      <div className="glass-panel" style={{ flex: 1, padding: 0, overflow: 'hidden', display: 'flex', flexDirection: 'column', border: incidents.length > 0 ? "1px solid rgba(244, 63, 94, 0.3)" : "" }}>
        {loading && incidents.length === 0 ? (
          <div style={{ padding: '3rem', textAlign: 'center', color: 'var(--text-muted)' }}>Syncing events...</div>
        ) : incidents.length === 0 ? (
          <div style={{ display: 'flex', flexDirection: 'column', alignItems: 'center', justifyContent: 'center', flex: 1, color: 'var(--success-color)', padding: '4rem' }}>
              <ShieldCheck size={64} style={{ marginBottom: '1rem', filter: 'drop-shadow(0 0 20px rgba(16,185,129,0.4))' }} />
              <h2 style={{ fontSize: '1.4rem', fontWeight: 600, color: 'var(--text-primary)' }}>System Secure</h2>
              <p style={{ color: 'var(--text-secondary)', marginTop: '0.5rem' }}>No active threats detected in this session.</p>
          </div>
        ) : (
          <div style={{ overflow: 'auto', flex: 1 }}>
            <table className="data-table" style={{ width: '100%', borderCollapse: 'collapse' }}>
              <thead style={{ position: 'sticky', top: 0, background: 'rgba(10,12,20,0.95)', backdropFilter: 'blur(10px)', zIndex: 1 }}>
                <tr>
                  <th style={{ padding: '1rem' }}>Timestamp</th>
                  <th>Severity</th>
                  <th>Details</th>
                  <th>Recommendation</th>
                  <th style={{ textAlign: 'right' }}>Action</th>
                </tr>
              </thead>
              <tbody>
                {incidents.map((inc) => {
                  const isHigh = inc.severity.toLowerCase().includes('high');
                  return (
                    <tr key={inc.id} style={{ transition: '0.2s', borderBottom: '1px solid var(--border-light)' }}>
                      <td style={{ padding: '1rem', color: 'var(--text-muted)', fontFamily: 'JetBrains Mono, monospace', fontSize: '0.75rem' }}>
                        {inc.timestamp}
                      </td>
                      <td>
                        <span className={`badge ${isHigh ? 'badge-danger' : 'badge-warning'}`}>
                          {inc.severity}
                        </span>
                      </td>
                      <td style={{ fontWeight: 500, color: 'var(--text-primary)', maxWidth: '300px', whiteSpace: 'nowrap', overflow: 'hidden', textOverflow: 'ellipsis' }}>
                        {inc.message}
                      </td>
                      <td style={{ color: 'var(--accent-color)', fontSize: '0.75rem', fontWeight: 500 }}>
                        {getSolution(inc.message)}
                      </td>
                      <td style={{ textAlign: 'right', paddingRight: '1rem' }}>
                        <button 
                          className="btn" 
                          onClick={() => resolveIncident(inc.id)} 
                          style={{ padding: '0.3rem 0.7rem', fontSize: '0.7rem', borderRadius: '8px', background: 'rgba(16,185,129,0.1)', color: 'var(--success-color)', borderColor: 'rgba(16,185,129,0.2)' }}>
                          <CheckCircle size={12} /> Resolve
                        </button>
                      </td>
                    </tr>
                  )
                })}
              </tbody>
            </table>
          </div>
        )}
      </div>
    </div>
  );
}
