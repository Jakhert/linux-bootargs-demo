# Bootargs i wczesny proces startu Linuxa (ARM / U-Boot / QEMU)

Projekt prezentujący mechanikę przekazywania parametrów startowych (`bootargs`) z bootloadera U-Boot poprzez węzeł `/chosen` drzewa urządzeń (FDT) do sekcji `.init.setup` jądra Linuxa oraz przestrzeni użytkownika (`PID 1`).

## Struktura repozytorium
* `src/bootarg_demo.c` – sterownik jądra rejestrujący własny parser `__setup()` oraz parametr `module_param()`.
* `src/my_init.c` – minimalistyczny program `init` (`PID 1`) wypisujący przekazane tablice `argv[]` oraz `envp[]`.
* `images/` – gotowe obrazy binarne (`u-boot`, `zImage`, `vexpress-v2p-ca9.dtb`, `uInitrd`, `vmlinux`).
* `scripts/` – skrypty uruchamiające QEMU (`run_qemu.sh` dla Linux/WSL oraz `run_qemu.ps1` dla Windows).
* `slides/` – prezentacja w formacie PDF oraz kod źródłowy LaTeX.
* `backup/` – nagranie wideo z przebiegu demonstracji.

## Uruchomienie demo
* **Linux / WSL:** `./scripts/run_qemu.sh`
* **Windows (PowerShell):** `.\scripts\run_qemu.ps1`
