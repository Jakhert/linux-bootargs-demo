#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static int tryb_serwisowy = 0;
module_param(tryb_serwisowy, int, 0444);
MODULE_PARM_DESC(tryb_serwisowy, "Flaga sterujaca z bootargs (bootarg_demo.tryb_serwisowy=1)");

static char custom_msg[64] = "BRAK";

/* Wczesny parser rejestrowany w sekcji ELF .init.setup */
static int __init parse_custom_flag(char *str)
{
    if (str) {
        strscpy(custom_msg, str, sizeof(custom_msg));
        pr_emerg("[BOOTARG_DEMO] __setup() przechwycil flage przed initcall: '%s'\n", custom_msg);
    }
    return 1;
}
__setup("custom_flag=", parse_custom_flag);

static int __init bootarg_demo_init(void)
{
    pr_emerg("[BOOTARG_DEMO] Inicjalizacja sterownika! tryb_serwisowy = %d, custom_msg = '%s'\n",
             tryb_serwisowy, custom_msg);
    return 0;
}

module_init(bootarg_demo_init);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jakub Hertmanowski");
MODULE_DESCRIPTION("Demo parsowania bootargs w sekcji .init.setup oraz module_param");
