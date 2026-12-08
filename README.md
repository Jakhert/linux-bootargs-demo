# Bootargs i wczesny proces startu Linuxa (ARM / U-Boot / QEMU)

Projekt prezentujący mechanikę przekazywania parametrów startowych (`bootargs`) z bootloadera U-Boot poprzez węzeł `/chosen` drzewa urządzeń (FDT) do sekcji `.init.setup` jądra Linuxa oraz przestrzeni użytkownika (`PID 1`).

## Struktura repozytorium
- `src/bootarg_demo.c` – sterownik jądra rejestrujący własny parser `__setup()` oraz parametr `module_param()`.
- `src/my_init.c` – minimalistyczny program `init` (`PID 1`) wypisujący przekazane tablice `argv[]` oraz `envp[]`.
- `images/` – gotowe obrazy binarne (`u-boot`, `zImage`, `vexpress-v2p-ca9.dtb`, `uInitrd`, `vmlinux`).
- `scripts/` – skrypty uruchamiające QEMU (`run_qemu.sh` dla Linux/WSL oraz `run_qemu.ps1` dla Windows).
- `slides/` – prezentacja w formacie PDF oraz kod źródłowy LaTeX.
- `backup/` – nagranie wideo z przebiegu demonstracji.

---

## Mapa pamięci RAM w środowisku QEMU (Versatile Express CA9)
| Adres fizyczny | Zawartość | Opis |
| :--- | :--- | :--- |
| `0x60008000` | `zImage` | Skompresowany obraz jądra Linux 6.6 |
| `0x61000000` | `vexpress-v2p-ca9.dtb` | Binarny plik Device Tree (FDT) |
| `0x62000000` | `uInitrd` | Skompresowany system plików `initramfs` (z nagłówkiem U-Boota) |

---

## Instrukcja uruchomienia demo krok po kroku

### Etap 1: Inspekcja pliku ELF jądra przed uruchomieniem
Przed startem emulatora można zweryfikować symbole tablicy `obs_kernel_param` wygenerowane przez skrypt linkera (`vmlinux.lds.S`) dla makr `__setup()` i `early_param()`:

```bash
arm-linux-gnueabihf-objdump -t images/vmlinux | grep __setup
```

---

### Etap 2: Uruchomienie emulatora QEMU i zatrzymanie U-Boota
Uruchom skrypt startowy odpowiedni dla Twojego systemu operacyjnego:

* **Linux / WSL:**
  ```bash
  ./scripts/run_qemu.sh
  ```
* **Windows (PowerShell):**
  ```powershell
  Set-ExecutionPolicy -ExecutionPolicy Bypass -Scope Process
  .\scripts\run_qemu.ps1
  ```

Natychmiast po pojawieniu się komunikatu `Hit any key to stop autoboot:` naciśnij **Enter**, aby zatrzymać automatyczny rozruch i przejść do konsoli U-Boota (`=>`).

---

### Etap 3: Inspekcja drzewa urządzeń (FDT) w U-Boocie
Wskaż U-Bootowi adres załadowanego do RAM pliku `.dtb` i wyświetl zawartość węzła `/chosen` przed jego modyfikacją:

```text
fdt addr 0x61000000
fdt print /chosen
```
*(Węzeł nie posiada jeszcze właściwości `bootargs` – zostanie ona wstrzyknięta dopiero przez komendę `bootz`).*

---

### Etap 4: Test 1 – Wyścig o konsolę (`console=null` vs `earlycon`)
Wyłączenie standardowej konsoli TTY przy jednoczesnym wymuszeniu wczesnego logowania sprzętowego bezpośrednio przez rejestry MMIO kontrolera PL011 UART (z pominięciem `initramfs`):

```text
setenv bootargs "console=null earlycon=pl011,0x10009000"
bootz 0x60008000 - 0x61000000
```

**Obserwowany przebieg:**
1. W **Fazie 1** (`parse_early_param()`) aktywuje się wczesna konsola: `earlycon: pl011 at MMIO 0x10009000`.
2. W **Fazie 2** (`parse_args()`) inicjalizuje się podsystem TTY i z powodu parametru `console=null` przejmuje wyjście (`console [ttyAMA0] disabled`), przez co logi na terminalu urywają się.

*(Aby przejść do kolejnego testu, zrestartuj QEMU: naciśnij `Ctrl+A`, następnie `X`, po czym ponownie uruchom skrypt z Etapu 2 i zatrzymaj autoboot).*

---

### Etap 5: Test 2 – Własny sterownik (`__setup` / `module_param`) oraz `PID 1`
Uruchomienie pełnego systemu z ramdyskiem (`0x62000000`) i przekazanie flag dla jądra, parametru modułu, zmiennej środowiskowej oraz argumentów za separatorem `--`:

```text
setenv bootargs "console=ttyAMA0,115200 custom_flag=WITAM_Z_UBOOTA bootarg_demo.tryb_serwisowy=1 TRYB_ENV=AWARYJNY -- --flaga-dla-pid1"
bootz 0x60008000 0x62000000 0x61000000
```

**Obserwowany przebieg:**
1. **Wczesne parsowanie (`__setup`):** Zanim ruszą funkcje `initcall`, sterownik przechwytuje własną flagę:
   ```text
   [BOOTARG_DEMO] __setup() przechwycil flage przed initcall: 'WITAM_Z_UBOOTA'
   ```
2. **Inicjalizacja sterownika (`module_param`):** Podczas ładowania modułu zmienna `tryb_serwisowy` ma już wartość przekazaną z bootloadera:
   ```text
   [BOOTARG_DEMO] Inicjalizacja sterownika! tryb_serwisowy = 1, custom_msg = 'WITAM_Z_UBOOTA'
   ```
3. **Przekazanie danych do przestrzeni użytkownika (`PID 1`):** Program `/init` (`my_init`) wyświetla odebrane tablice:
   ```text
   [PID 1] Argumenty wywolania (argv - tokeny po '--'):
     argv[0] = "/init"
     argv[1] = "--flaga-dla-pid1"
   [PID 1] Zmienne srodowiskowe (envp z bootargs):
     envp[0] = "HOME=/"
     envp[1] = "TERM=linux"
     envp[2] = "TRYB_ENV=AWARYJNY"
   ```

---

### Etap 6: Weryfikacja w działającym systemie (powłoka `/ #`)
Po uruchomieniu powłoki `/bin/sh` w QEMU zweryfikuj przekazane parametry z poziomu wirtualnych systemów plików `/proc` i `/sys`:

```sh
cat /proc/cmdline
dmesg | grep BOOTARG_DEMO
cat /sys/module/bootarg_demo/parameters/tryb_serwisowy
```

---

## Sterowanie emulatorem QEMU
- **Zakończenie pracy QEMU:** naciśnij `Ctrl+A`, puść klawisze, a następnie naciśnij `X`.
- **Wyświetlenie pomocy monitora QEMU:** naciśnij `Ctrl+A`, a następnie `H`.
