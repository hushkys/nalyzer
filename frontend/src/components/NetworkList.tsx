import { useState, useEffect } from 'react';
import { Network, RefreshCcw } from 'lucide-react';

export default function NetworkList() {
  const [sockets, setSockets] = useState<any[]>([]);
  const [loading, setLoading] = useState(true);

  const fetchSockets = async () => {
    try {
      setLoading(true);
      const res = await fetch('/api/network');
      const data = await res.json();
      setSockets(data);
    } catch {
      console.error("Failed fetching sockets");
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    fetchSockets();
    const intv = setInterval(fetchSockets, 5000);
    return () => clearInterval(intv);
  }, []);

  return (
    <>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '1rem' }}>
        <h1 style={{ fontSize: '1.2rem', fontWeight: 600, fontFamily: 'Roboto Mono' }}>[ACTIVE_SOCKETS]</h1>
        <button className="btn" onClick={fetchSockets}>
           <RefreshCcw size={14}/> REFRESH
        </button>
      </div>

      <div className="glass-panel" style={{ overflowX: 'auto', maxHeight: '70vh' }}>
        {loading && sockets.length === 0 ? (
          <div>[APP] SYNCING SOCKET LIST...</div>
        ) : (
          <table className="data-table">
            <thead style={{ position: 'sticky', top: 0, zIndex: 10 }}>
              <tr>
                <th>PROTOCOL</th>
                <th>LOCAL_IP</th>
                <th>L_PORT</th>
                <th>REMOTE_IP</th>
                <th>R_PORT</th>
                <th>STATE</th>
                <th>APP_PID</th>
              </tr>
            </thead>
            <tbody>
              {sockets.map((s, idx) => (
                <tr key={idx}>
                  <td style={{ color: 'var(--accent-color)' }}>{s.protocol}</td>
                  <td style={{ color: 'var(--text-primary)' }}>{s.localAddress}</td>
                  <td style={{ color: 'var(--text-secondary)' }}>{s.localPort}</td>
                  <td style={{ color: s.remoteAddress !== '0.0.0.0' ? 'var(--danger-color)' : 'var(--text-primary)' }}>{s.remoteAddress}</td>
                  <td style={{ color: 'var(--text-secondary)' }}>{s.remotePort}</td>
                  <td>
                    <span className={`badge ${s.state === 'ESTABLISHED' ? 'badge-success' : s.state === 'LISTEN' ? 'badge-info' : ''}`}>
                      {s.state}
                    </span>
                  </td>
                  <td style={{ fontWeight: 600 }}>{s.pid}</td>
                </tr>
              ))}
            </tbody>
          </table>
        )}
      </div>
    </>
  );
}
