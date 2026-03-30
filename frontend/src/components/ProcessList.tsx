import { useState, useEffect } from 'react';
import { TerminalSquare, RefreshCcw, ShieldAlert } from 'lucide-react';

export default function ProcessList() {
  const [processes, setProcesses] = useState<any[]>([]);
  const [loading, setLoading] = useState(true);
  const [targetKill, setTargetKill] = useState<any>(null);

  const fetchProcesses = async () => {
    try {
      setLoading(true);
      const res = await fetch('/api/processes');
      const data = await res.json();
      setProcesses(data);
    } catch (e) {
      console.error(e);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    fetchProcesses();
    const intv = setInterval(fetchProcesses, 5000);
    return () => clearInterval(intv);
  }, []);

  const confirmKill = async () => {
    if (!targetKill) return;
    try {
      const res = await fetch('/api/kill', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ pid: targetKill.pid })
      });
      const data = await res.json();
      if (data.success) {
        setTargetKill(null);
        fetchProcesses();
      } else {
        alert("Failed to kill process (Access Denied / Protected)");
      }
    } catch {
      alert("Network error talking to Backend");
    }
  };

  return (
    <>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '1rem' }}>
        <h1 style={{ fontSize: '1.2rem', fontWeight: 600, fontFamily: 'Roboto Mono' }}>[RUNNING_PROCESSES]</h1>
        <button className="btn" onClick={fetchProcesses}>
          <RefreshCcw size={14}/> REFRESH
        </button>
      </div>

      <div className="glass-panel" style={{ overflowX: 'auto', maxHeight: '70vh' }}>
        {loading && processes.length === 0 ? (
          <div>[APP] SYNCING PROCESS LIST...</div>
        ) : (
          <table className="data-table">
            <thead style={{ position: 'sticky', top: 0, zIndex: 10 }}>
              <tr>
                <th>PID</th>
                <th>PROCESS_NAME</th>
                <th>EXECUTABLE_PATH</th>
                <th>MEM_USAGE</th>
                <th>ACTION</th>
              </tr>
            </thead>
            <tbody>
              {processes.map(p => (
                <tr key={p.pid}>
                  <td style={{ color: 'var(--accent-color)', fontWeight: 600 }}>{p.pid}</td>
                  <td style={{ color: 'var(--text-primary)' }}>{p.name}</td>
                  <td style={{ color: 'var(--text-secondary)', fontSize: '0.7rem', maxWidth: '350px', whiteSpace: 'nowrap', overflow: 'hidden', textOverflow: 'ellipsis' }} title={p.path}>
                    {p.path}
                  </td>
                  <td>{(p.memoryUsage / 1024 / 1024).toFixed(1)} MB</td>
                  <td>
                    <button 
                      className="btn btn-danger" 
                      onClick={() => setTargetKill(p)}
                    >
                      TERMINATE
                    </button>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        )}
      </div>

      {targetKill && (
        <div style={{ position: 'fixed', top: 0, left: 0, right: 0, bottom: 0, background: 'rgba(0,0,0,0.8)', backdropFilter: 'blur(2px)', display: 'flex', alignItems: 'center', justifyContent: 'center', zIndex: 1000 }}>
          <div className="glass-panel" style={{ width: '450px', padding: '1.5rem', border: '1px solid var(--danger-color)' }}>
            <div style={{ display: 'flex', gap: '0.75rem', color: 'var(--danger-color)', marginBottom: '1rem', alignItems: 'center' }}>
               <ShieldAlert size={20} />
               <h2 style={{ fontSize: '1.1rem', fontFamily: 'Roboto Mono' }}>[SYS_TERM_WARNING]</h2>
            </div>
            <p style={{ marginBottom: '1.5rem', color: 'var(--text-secondary)', fontSize: '0.85rem', lineHeight: 1.5 }}>
              CRITICAL WARNING: Terminating process <strong>{targetKill.name}</strong> (PID: {targetKill.pid}) may cause system instability or data loss if it is a core Windows component.
              <br/><br/>
              Target: <span style={{ fontFamily: 'monospace', color: 'var(--text-primary)' }}>{targetKill.path}</span>
            </p>
            <div style={{ display: 'flex', gap: '1rem', justifyContent: 'flex-end' }}>
              <button className="btn" onClick={() => setTargetKill(null)}>ABORT</button>
              <button className="btn btn-danger" onClick={confirmKill}>CONFIRM_TERMINATE</button>
            </div>
          </div>
        </div>
      )}
    </>
  );
}
