import { useEffect, useState, useRef } from 'react';

interface ContextMenuProps {
  items: { label: string; icon?: any; onClick: () => void; danger?: boolean }[];
  triggerRef: React.RefObject<HTMLElement>;
}

export default function ContextMenu({ items, triggerRef }: ContextMenuProps) {
  const [visible, setVisible] = useState(false);
  const [position, setPosition] = useState({ x: 0, y: 0 });
  const menuRef = useRef<HTMLDivElement>(null);

  useEffect(() => {
    const handleContextMenu = (e: MouseEvent) => {
      if (triggerRef.current && triggerRef.current.contains(e.target as Node)) {
        e.preventDefault();
        setPosition({ x: e.pageX, y: e.pageY });
        setVisible(true);
      } else {
        setVisible(false);
      }
    };

    const handleClick = () => setVisible(false);

    window.addEventListener('contextmenu', handleContextMenu);
    window.addEventListener('click', handleClick);
    return () => {
      window.removeEventListener('contextmenu', handleContextMenu);
      window.removeEventListener('click', handleClick);
    };
  }, [triggerRef]);

  if (!visible) return null;

  return (
    <div
      ref={menuRef}
      className="glass-panel"
      style={{
        position: 'fixed',
        top: position.y,
        left: position.x,
        zIndex: 5000,
        minWidth: '160px',
        padding: '0.4rem',
        boxShadow: '0 8px 32px rgba(0,0,0,0.5)',
        border: '1px solid var(--border-color)',
        animation: 'fadeIn 0.1s ease-out'
      }}
    >
      {items.map((item, i) => (
        <div
          key={i}
          className="context-menu-item"
          onClick={item.onClick}
          style={{
            padding: '0.5rem 0.8rem',
            fontSize: '0.75rem',
            cursor: 'pointer',
            borderRadius: '4px',
            display: 'flex',
            alignItems: 'center',
            gap: '0.6rem',
            color: item.danger ? 'var(--danger-color)' : 'var(--text-primary)',
            transition: 'background 0.1s'
          }}
          onMouseEnter={(e) => (e.currentTarget.style.background = 'rgba(255,255,255,0.05)')}
          onMouseLeave={(e) => (e.currentTarget.style.background = 'transparent')}
        >
          {item.icon && <item.icon size={12} />}
          {item.label}
        </div>
      ))}
    </div>
  );
}
