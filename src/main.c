#include <stdio.h>
#include <locale.h>
#include <libintl.h>

#define _(s) gettext(s)

int main(void) {
    // 设置语言环境为系统默认（自动使用 LANG 环境变量）
    // 或使用 setlocale(LC_ALL, "zh_CN.UTF-8") 设置语言环境
    setlocale(LC_ALL, "");
    bindtextdomain("lang", "i18n/locale");
    textdomain("lang");

    printf(_("Hello!\n"));
    printf(_("Welcome to the gettext demo.\n"));
    printf(_("This program shows how to switch languages.\n"));

    const char *user = "cheungxiongwei";
    printf(_("Nice to meet you, %s!\n"), user);

    return 0;
}