#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
char **init(int n)
{
    const char *sports[] = {"golf",   "hockey", "football", "cricket",
                            "tennis", "boxing", "skiing",   "chess"};
    char **a = malloc(n * sizeof(char *));
    if (!a) return NULL;
    for (int i = 0; i < n; i++)
    {
        a[i] = _strdup(sports[rand() % 8]);
        if (!a[i])
        {
            while (i > 0)
                free(a[--i]);
            free(a);
            return NULL;
        }
    }
    return a;
}
void print(char **a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d. %s\n", i + 1, a[i]);
}
int compare(const void *p, const void *q)
{
    return strcmp(*(char *const *)p, *(char *const *)q);
}
void sports(void)
{
    char **a = init(10), *b[10], s[100];
    if (!a) return;
    print(a, 10);
    int k;
    puts("Номер строки для замены и новое название");
    if (scanf("%d", &k) == 1 && k >= 1 && k <= 10 && scanf(" %99[^\n]", s) == 1)
    {
        char *t = _strdup(s);
        if (t)
        {
            free(a[k - 1]);
            a[k - 1] = t;
        }
    }
    memcpy(b, a, sizeof b);
    qsort(b, 10, sizeof(char *), compare);
    puts("После сортировки");
    print(b, 10);
    puts("Исходный порядок");
    print(a, 10);
    for (int i = 0; i < 10; i++)
        free(a[i]);
    free(a);
}
typedef struct
{
    char *author, *title;
} Book;
int words(char *s, char *key)
{
    int n = 0;
    char *sep = " \t,.;:!?-\"()";
    while (*s)
    {
        s += strspn(s, sep);
        size_t len = strcspn(s, sep);
        if (!len) break;
        if (!key || (strlen(key) == len && !strncmp(s, key, len))) n++;
        s += len;
    }
    return n;
}
int letters(char *s)
{
    wchar_t text[512];
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, text, 512), count = 0;
    for (int i = 0; i < n; i++)
        if (IsCharAlphaW(text[i])) count++;
    return count;
}
int mode;
int by_book(const void *p, const void *q)
{
    const Book *a = p, *b = q;
    int d = 0;
    if (mode == 1) d = strcmp(a->author, b->author);
    if (mode == 3) d = letters(a->title) - letters(b->title);
    if (mode == 4) d = words(a->title, NULL) - words(b->title, NULL);
    return d ? d : strcmp(a->title, b->title);
}
int repeated(Book *a, int i)
{
    for (int j = 0; j < i; j++)
    {
        if (mode == 5 && !strcmp(a[i].author, a[j].author)) return 1;
        if (mode == 6 && !strcmp(a[i].title, a[j].title)) return 1;
    }
    return 0;
}
void library(void)
{
    Book a[500];
    char file[200], s[512], t[512], key[512] = "";
    int n = 0, k = 0;
    puts("Имя файла, например books.txt");
    if (scanf("%199s", file) != 1) return;
    FILE *f = fopen(file, "r");
    if (!f)
    {
        puts("Файл не найден");
        return;
    }
    while (n < 500 && fgets(s, sizeof s, f))
    {
        if (!fgets(t, sizeof t, f))
        {
            puts("Пропущено название");
            break;
        }
        s[strcspn(s, "\r\n")] = 0;
        t[strcspn(t, "\r\n")] = 0;
        a[n].author = _strdup(s);
        a[n].title = _strdup(t);
        if (!a[n].author || !a[n].title)
        {
            free(a[n].author);
            free(a[n].title);
            break;
        }
        n++;
    }
    fclose(f);
    puts("1. Автор и название  2. Книги автора  3. Длина названия  4. Число слов");
    puts("5. Одна книга каждого автора  6. Без повторов  7. По слову  8. По числу слов");
    if (scanf("%d", &mode) == 1 && mode >= 1 && mode <= 8)
    {
        if (mode == 2 || mode == 7)
        {
            puts(mode == 2 ? "Автор" : "Слово");
            scanf(" %511[^\n]", key);
        }
        if (mode == 8)
        {
            puts("Сколько слов?");
            scanf("%d", &k);
        }
        if (mode <= 4) qsort(a, n, sizeof(Book), by_book);
        int found = 0;
        for (int i = 0; i < n; i++)
        {
            if (mode == 2 && strcmp(a[i].author, key)) continue;
            if ((mode == 5 || mode == 6) && repeated(a, i)) continue;
            if (mode == 7 && !words(a[i].title, key)) continue;
            if (mode == 8 && words(a[i].title, NULL) != k) continue;
            printf("%d. %s — %s\n", ++found, a[i].author, a[i].title);
        }
        if (!found) puts("Ничего не найдено");
    }
    for (int i = 0; i < n; i++)
    {
        free(a[i].author);
        free(a[i].title);
    }
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));
    int k;
    while (1)
    {
        puts("1. Виды спорта  2. Книги  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        if (k == 1) sports();
        if (k == 2) library();
    }
    return 0;
}
