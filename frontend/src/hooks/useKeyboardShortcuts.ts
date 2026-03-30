import { useEffect } from 'react';

export function useKeyboardShortcuts(shortcuts: { key: string; ctrl?: boolean; alt?: boolean; action: () => void }[]) {
  useEffect(() => {
    const handleKeyDown = (e: KeyboardEvent) => {
      shortcuts.forEach(s => {
        const keyMatch = e.key.toLowerCase() === s.key.toLowerCase();
        const ctrlMatch = s.ctrl ? (e.ctrlKey || e.metaKey) : !e.ctrlKey;
        const altMatch = s.alt ? e.altKey : !e.altKey;

        if (keyMatch && ctrlMatch && altMatch) {
          e.preventDefault();
          s.action();
        }
      });
    };

    window.addEventListener('keydown', handleKeyDown);
    return () => window.removeEventListener('keydown', handleKeyDown);
  }, [shortcuts]);
}
