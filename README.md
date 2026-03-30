# Nalyzer+

## Nová verze instalátoru (jeden krok)

1. Uprav **verzi** v souboru `installer\NalyzerSetup.iss` nahoře:  
   `#define MyAppVersion "3.0.0"`
2. Dvojklik na **`Build Release.bat`** ve kořeni projektu.  
   Potřebuješ: **Node.js**, **Visual Studio 2022** (nebo Build Tools) s C++, **Inno Setup 6**.
3. Výsledek: **`output\NalyzerPlus-Setup-{verze}.exe`**

Podrobnosti a řešení chyb jsou v komentářích uvnitř `scripts\build-release.bat`.

### Instalátor (chování)

- **Aktualizace:** Přepíše `nalyzer_backend.exe` a složku `public`. Soubory **`nalyzer.db`** a **`signatures.json`** instalační balíček neobsahuje — při přeinstalaci nad existující složku tedy **zůstanou**, pokud už tam jsou.
- **Méně oken „zavřete aplikace“:** Je vypnuté agresivní `CloseApplications=force`; před zápisem souborů se v kódu zastaví služba a proces.
- **Vlastní okno bez systémového rámečku** (jako u moderních instalátorů mimo Windows vzhled) **Inno Setup nativně neumí** — by byl samostatný instalátor (WinUI / WPF / Qt / Electron). V `NalyzerSetup.iss` je k tomu poznámka.

### Složky

| Složka | Účel |
|--------|------|
| `assets/` | Ikona a obrázky průvodce instalací |
| `installer/` | `NalyzerSetup.iss` |
| `frontend/` | React UI |
| `backend/` | C++ server + po buildu `public/` s UI |
| `output/` | Vygenerovaný `.exe` instalátor |
| `scripts/tools/` | Volitelné pomocné skripty (ikona, BMP) |
