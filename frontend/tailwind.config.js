/** @type {import('tailwindcss').Config} */
export default {
  content: [
    "./index.html",
    "./src/**/*.{js,ts,jsx,tsx}",
  ],
  darkMode: ['class', '[data-theme="dark"]'],
  theme: {
    extend: {
      colors: {
        surface: 'var(--bg-surface)',
        panel: 'var(--bg-panel)',
        border: 'var(--border-color)',
        'border-light': 'var(--border-light)',
        primary: 'var(--text-primary)',
        secondary: 'var(--text-secondary)',
        muted: 'var(--text-muted)',
        accent: 'var(--accent-blue)',
        'status-critical': 'var(--status-critical)',
        'status-warning': 'var(--status-warning)',
        'status-success': 'var(--status-success)',
      },
      boxShadow: {
        'mac': '0 4px 15px -3px rgba(0,0,0,0.05), 0 1px 3px rgba(0,0,0,0.02)',
        'mac-dark': '0 4px 15px -3px rgba(0,0,0,0.3), 0 1px 3px rgba(0,0,0,0.1)',
        'mac-popover': '0 20px 60px -10px rgba(0,0,0,0.15), 0 0 1px rgba(0,0,0,0.1)',
        'mac-popover-dark': '0 20px 60px -10px rgba(0,0,0,0.5), 0 0 1px rgba(0,0,0,0.4)',
      },
      fontFamily: {
        sans: ['"SF Pro Text"', '-apple-system', 'BlinkMacSystemFont', '"Inter"', 'sans-serif'],
        mono: ['"SF Mono"', '"JetBrains Mono"', 'monospace'],
      },
    },
  },
  plugins: [],
}