import { useState, useEffect } from 'react';
import { Shield, ShieldAlert, CheckCircle, RefreshCcw, X, ExternalLink, Info } from 'lucide-react';
import { toast } from 'react-toastify';

const GUIDANCE: Record<string, { title: string; steps: string[] }> = {
  'GUIDE_VPN': {
    title: 'How to secure your connection with a VPN',
    steps: [
      'Install a trusted VPN client: NordVPN, Mullvad, ProtonVPN, or Windscribe.',
      'Launch the VPN application and sign in.',
      'Connect to the nearest low-latency server.',
      'Verify your IP has changed at whatismyip.com.',
      'Return here and click RE-SCAN to confirm detection.'
    ]
  },
  'N/A': {
    title: 'Manual action required',
    steps: [
      'This setting cannot be auto-mitigated from Nalyzer+.',
      'Open Windows Settings (Win+I) and navigate to the relevant section.',
      'Apply the recommended change manually.',
      'Return here and click RE-SCAN to verify.'
    ]
  }
};

export default function SecurityPosture() {
  const [vulns, setVulns] = useState<any[]>([]);
  const [loading, setLoading] = useState(true);
  const [guideModal, setGuideModal] = useState<string | null>(null);

  const fetchPosture = async () => {
    try {
      setLoading(true);
      const res = await fetch('/api/security_posture');
      setVulns(await res.json());
    } catch { } finally { setLoading(false); }
  };

  useEffect(() => { fetchPosture(); }, []);

  const handleMitigate = async (action: string, name: string) => {
    if (action === 'GUIDE_VPN' || action === 'N/A') {
      setGuideModal(action);
      return;
    }
    try {
      const res = await fetch('/api/mitigate', {
        method: 'POST', headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ action })
      });
      const result = await res.json();
      if (result.success) {
        toast.success(`Mitigated: ${name}`, { theme: "dark" });
        fetchPosture();
      } else {
        toast.error(`Failed. Re-launch as Administrator.`, { theme: "dark" });
      }
    } catch { toast.error('Network error', { theme: "dark" }); }
  };

  const secureCount = vulns.filter(v => v.isMitigated).length;
  const totalCount = vulns.length || 1;
  const scorePercent = Math.round((secureCount / totalCount) * 100);
  const scoreColor = scorePercent >= 80 ? 'var(--success-color)' : scorePercent >= 50 ? '#f59e0b' : 'var(--danger-color)';

  return (
    <>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '0.75rem' }}>
        <h1 style={{ fontSize: '1rem', fontWeight: 600, fontFamily: 'Roboto Mono', display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
          <Shield size={18} color="var(--accent-color)" /> Security Posture
        </h1>
        <div style={{ display: 'flex', alignItems: 'center', gap: '1rem' }}>
          <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
            <div style={{ width: '120px', height: '6px', background: 'rgba(255,255,255,0.05)', borderRadius: '3px' }}>
              <div style={{ width: `${scorePercent}%`, height: '100%', background: scoreColor, borderRadius: '3px', transition: 'width 0.5s' }} />
            </div>
            <span style={{ fontFamily: 'Roboto Mono', fontWeight: 700, fontSize: '0.85rem', color: scoreColor }}>{scorePercent}%</span>
          </div>
          <button className="btn" onClick={fetchPosture}><RefreshCcw size={13} /> Re-scan</button>
        </div>
      </div>

      <div className="glass-panel" style={{ overflow: 'auto' }}>
        {loading ? <div style={{ padding: '1rem', color: 'var(--text-secondary)' }}>Scanning system registry...</div>
        : vulns.length === 0 ? <div style={{ padding: '2rem', textAlign: 'center', color: 'var(--text-secondary)' }}>No data.</div>
        : (
          <table className="data-table">
            <thead><tr>
              <th>Component</th>
              <th>Description</th>
              <th>Level</th>
              <th>Status</th>
              <th>Action</th>
            </tr></thead>
            <tbody>
              {vulns.map((v) => (
                <tr key={v.id}>
                  <td style={{ fontWeight: 600 }}>{v.name}</td>
                  <td style={{ color: 'var(--text-secondary)', fontSize: '0.75rem', whiteSpace: 'normal', maxWidth: '300px' }}>{v.description}</td>
                  <td>
                    <span className={`badge ${v.severity === 'Critical' ? 'badge-danger' : v.severity === 'High' ? 'badge-warning' : 'badge-info'}`}>
                      {v.severity}
                    </span>
                  </td>
                  <td>
                    {v.isMitigated ? (
                      <span style={{ color: 'var(--success-color)', display: 'flex', alignItems: 'center', gap: '4px', fontWeight: 600, fontSize: '0.75rem' }}>
                        <CheckCircle size={13} /> Secure
                      </span>
                    ) : (
                      <div style={{ display: 'flex', flexDirection: 'column', gap: '4px' }}>
                        <span style={{ color: 'var(--danger-color)', display: 'flex', alignItems: 'center', gap: '4px', fontWeight: 600, fontSize: '0.75rem' }}>
                          <ShieldAlert size={13} /> Vulnerable
                        </span>
                        {v.remediation && (
                          <span style={{ fontSize: '0.65rem', color: 'var(--accent-color)', fontStyle: 'italic', maxWidth: '200px' }}>
                            Fix: {v.remediation}
                          </span>
                        )}
                      </div>
                    )}
                  </td>
                  <td>
                    {!v.isMitigated ? (
                      <button className="btn btn-primary" onClick={() => handleMitigate(v.mitigateAction, v.name)} style={{ fontSize: '0.7rem', padding: '0.25rem 0.5rem' }}>
                        {(v.mitigateAction === 'GUIDE_VPN' || v.mitigateAction === 'N/A') ? <><Info size={11} /> Guide</> : <><Shield size={11} /> Fix</>}
                      </button>
                    ) : (
                      <span style={{ color: 'var(--text-secondary)', fontSize: '0.7rem', fontFamily: 'Roboto Mono' }}>OK</span>
                    )}
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        )}
      </div>

      {/* Guidance Modal */}
      {guideModal && (
        <div style={{ position: 'fixed', top: 0, left: 0, right: 0, bottom: 0, background: 'rgba(0,0,0,0.8)', backdropFilter: 'blur(4px)', display: 'flex', alignItems: 'center', justifyContent: 'center', zIndex: 1000 }}>
          <div className="glass-panel" style={{ width: '500px', maxWidth: '90vw', padding: '1.5rem', border: '1px solid var(--accent-color)' }}>
            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '1rem' }}>
              <h2 style={{ fontSize: '1rem', fontFamily: 'Roboto Mono', display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
                <Info size={18} color="var(--accent-color)" /> {GUIDANCE[guideModal]?.title || 'Guidance'}
              </h2>
              <button className="btn" onClick={() => setGuideModal(null)} style={{ padding: '0.2rem' }}><X size={16} /></button>
            </div>
            <ol style={{ paddingLeft: '1.2rem', display: 'flex', flexDirection: 'column', gap: '0.6rem' }}>
              {(GUIDANCE[guideModal]?.steps || []).map((step, i) => (
                <li key={i} style={{ color: 'var(--text-secondary)', fontSize: '0.85rem', lineHeight: 1.6 }}>{step}</li>
              ))}
            </ol>
            <div style={{ marginTop: '1.5rem', display: 'flex', justifyContent: 'flex-end' }}>
              <button className="btn btn-primary" onClick={() => setGuideModal(null)}>Understood</button>
            </div>
          </div>
        </div>
      )}
    </>
  );
}
