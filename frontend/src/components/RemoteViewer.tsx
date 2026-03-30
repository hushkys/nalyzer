import { useState, useEffect, useRef } from 'react';
import { Monitor, AlertTriangle } from 'lucide-react';

export default function RemoteViewer() {
  const [active, setActive] = useState(false);
  const [token, setToken] = useState('nalyzer_jwt_secret_2026');
  const canvasRef = useRef<HTMLCanvasElement>(null);
  const [fps, setFps] = useState(0);
  const wsRef = useRef<WebSocket | null>(null);
  const frameCount = useRef(0);
  const lastFpsTime = useRef(performance.now());
  const mouseState = useRef({ down: false, lastSent: 0 });

  useEffect(() => {
    if (!active) {
      if (wsRef.current) {
        wsRef.current.close();
        wsRef.current = null;
      }
      return;
    }

    const loc = window.location;
    const wsUri = (loc.protocol === "https:" ? "wss:" : "ws:") + "//" + loc.host + "/api/ws/remote?token=" + encodeURIComponent(token);
    const ws = new WebSocket(wsUri);
    wsRef.current = ws;
    ws.binaryType = "blob";

    ws.onopen = () => {
      console.log('RDP WebSocket connected');
    };

    ws.onmessage = (e) => {
      const blob = e.data;
      if (!(blob instanceof Blob)) return;

      const img = new Image();
      const url = URL.createObjectURL(blob);
      img.onload = () => {
        const canvas = canvasRef.current;
        if (canvas) {
          const ctx = canvas.getContext('2d');
          if (ctx) {
            if (canvas.width !== img.width) canvas.width = img.width;
            if (canvas.height !== img.height) canvas.height = img.height;
            ctx.drawImage(img, 0, 0);

            frameCount.current++;
            const now = performance.now();
            if (now - lastFpsTime.current > 1000) {
              setFps(Math.round((frameCount.current * 1000) / (now - lastFpsTime.current)));
              frameCount.current = 0;
              lastFpsTime.current = now;
            }
          }
        }
        URL.revokeObjectURL(url);
      };
      img.src = url;
    };

    ws.onclose = () => {
      console.log('RDP WebSocket closed');
      setActive(false);
      wsRef.current = null;
    };

    ws.onerror = (err) => {
      console.error('RDP WebSocket error', err);
      ws.close();
    };

    return () => {
      if (ws.readyState === WebSocket.OPEN || ws.readyState === WebSocket.CONNECTING) {
        ws.close();
      }
    };
  }, [active, token]);

  const sendInput = (type: string, e: React.MouseEvent | React.KeyboardEvent, x = 0, y = 0, key = 0) => {
    if (!wsRef.current || wsRef.current.readyState !== WebSocket.OPEN) return;
    wsRef.current.send(JSON.stringify({ type, x, y, key }));
  };

  const getNormCoords = (e: React.MouseEvent<HTMLCanvasElement>) => {
    if (!canvasRef.current) return { x: 0, y: 0 };
    const rect = canvasRef.current.getBoundingClientRect();
    const x = Math.max(0, Math.min(1, (e.clientX - rect.left) / rect.width));
    const y = Math.max(0, Math.min(1, (e.clientY - rect.top) / rect.height));
    return { x, y };
  };

  const handleMouseMove = (e: React.MouseEvent<HTMLCanvasElement>) => {
    const now = performance.now();
    if (now - mouseState.current.lastSent < 30) return; // limit to ~30fps for mouse events
    const { x, y } = getNormCoords(e);
    sendInput('move', e, x, y);
    mouseState.current.lastSent = now;
  };

  const handleMouseDown = (e: React.MouseEvent<HTMLCanvasElement>) => {
    e.preventDefault();
    mouseState.current.down = true;
    const { x, y } = getNormCoords(e);
    sendInput(e.button === 2 ? 'rclick' : 'click', e, x, y);
  };

  const handleContextMenu = (e: React.MouseEvent) => e.preventDefault();

  return (
    <div className="glass-panel" style={{ display: 'flex', flexDirection: 'column', gap: '0.75rem', flex: 1, outline: 'none' }} tabIndex={0}
         onKeyDown={(e) => sendInput('key', e, 0, 0, e.keyCode)}>
      <div className="section-header">
        <h2 className="section-title">
          <Monitor size={17} color="var(--accent-color)" /> Remote Desktop Viewer
        </h2>
        <div style={{ display: 'flex', gap: '0.5rem' }}>
          <button className={`btn ${active ? 'btn-danger' : 'btn-primary'}`} onClick={() => setActive(!active)}>
            {active ? 'DISCONNECT' : 'CONNECT TO DESKTOP'}
          </button>
        </div>
      </div>

      <div style={{ display: 'flex', gap: '1rem', alignItems: 'center', background: 'rgba(0,0,0,0.2)', padding: '0.6rem', borderRadius: '4px' }}>
        <div style={{ flex: 1 }}>
          <label style={{ fontSize: '0.65rem', color: 'var(--text-secondary)', display: 'block', marginBottom: '0.2rem' }}>REMOTE AUTH TOKEN (JWT)</label>
          <input 
            type="password" 
            value={token} 
            onChange={(e) => setToken(e.target.value)} 
            placeholder="Enter Bearer Token..."
            style={{ fontSize: '0.72rem', padding: '0.3rem' }}
          />
        </div>
        <div style={{ display: 'flex', gap: '1.5rem', paddingRight: '1rem' }}>
          <div>
            <div style={{ fontSize: '0.55rem', color: 'var(--text-muted)' }}>STATUS</div>
            <div style={{ display: 'flex', alignItems: 'center', gap: '0.3rem', fontSize: '0.7rem' }}>
              <div className={`status-dot ${active ? 'green' : 'red'}`} /> {active ? 'STREAMING' : 'OFFLINE'}
            </div>
          </div>
          <div>
            <div style={{ fontSize: '0.55rem', color: 'var(--text-muted)' }}>PERFORMANCE</div>
            <div style={{ fontSize: '0.7rem', fontFamily: 'JetBrains Mono' }}>{active ? `${fps} FPS` : '---'}</div>
          </div>
        </div>
      </div>

      <div className="rdp-container" style={{ 
        flex: 1, 
        minHeight: '400px', 
        background: '#000', 
        borderRadius: '6px', 
        overflow: 'hidden', 
        display: 'flex', 
        alignItems: 'center', 
        justifyContent: 'center',
        border: '1px solid var(--border-color)',
        position: 'relative'
      }}>
        {!active && (
          <div style={{ textAlign: 'center', color: 'var(--text-secondary)' }}>
            <Monitor size={48} style={{ opacity: 0.1, marginBottom: '0.5rem' }} />
            <p style={{ fontSize: '0.8rem' }}>Click Connect to initiate secure RDP session via WebSockets</p>
          </div>
        )}
        <canvas 
          ref={canvasRef} 
          onMouseMove={handleMouseMove}
          onMouseDown={handleMouseDown}
          onContextMenu={handleContextMenu}
          style={{ 
            maxWidth: '100%', 
            maxHeight: '100%', 
            display: active ? 'block' : 'none',
            boxShadow: '0 0 40px rgba(0,0,0,0.5)',
            cursor: active ? 'none' : 'default',
            objectFit: 'contain'
          }} 
        />
        
        {active && (
          <div style={{ position: 'absolute', top: '10px', right: '10px', display: 'flex', gap: '0.4rem', pointerEvents: 'none' }}>
            <div className="badge badge-info" style={{ opacity: 0.8 }}>WebSocket Stream</div>
            <div className="badge badge-purple" style={{ opacity: 0.8 }}>Interactive</div>
          </div>
        )}
      </div>

      <div className="glass-panel" style={{ padding: '0.6rem', fontSize: '0.72rem', background: 'rgba(245, 158, 11, 0.03)', border: '1px solid rgba(245, 158, 11, 0.1)' }}>
        <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', color: 'var(--warning-color)', marginBottom: '0.2rem', fontWeight: 600 }}>
          <AlertTriangle size={13} />SECURITY NOTICE
        </div>
        Remote Interaction enabled. High-speed WebSockets are synchronizing mouse and keyboard events. All interactions are logged in the SIEM audit trail.
      </div>
    </div>
  );
}
