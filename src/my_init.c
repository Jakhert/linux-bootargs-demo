#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mount.h>

int main(int argc, char *argv[], char *envp[])
{
    /* Montujemy wirtualne systemy plików jądra */
    mount("proc", "/proc", "proc", 0, NULL);
    mount("sysfs", "/sys", "sysfs", 0, NULL);

    printf("\n====================================================\n");
    printf(" [PID 1 - MY_INIT] Przejeto kontrole od jadra!\n");
    printf("====================================================\n");

    /* 1. Wypisujemy argv[] (wszystko po separatorze '--' w bootargs) */
    printf("[PID 1] Argumenty wywolania (argv - tokeny po '--'):\n");
    for (int i = 0; i < argc; i++) {
        printf("  argv[%d] = \"%s\"\n", i, argv[i]);
    }

    /* 2. Wypisujemy envp[] (nierozpoznane zmienne klucz=wartosc z bootargs) */
    printf("[PID 1] Zmienne srodowiskowe (envp z bootargs):\n");
    for (int i = 0; envp[i] != NULL; i++) {
        printf("  envp[%d] = \"%s\"\n", i, envp[i]);
    }

    printf("====================================================\n");
    printf(" Uruchamiam powloke /bin/sh...\n\n");

    /* Uruchamiamy interaktywnego shella BusyBox */
    char *sh_args[] = { "/bin/sh", NULL };
    execv("/bin/sh", sh_args);
    return 0;
}
