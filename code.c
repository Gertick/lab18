#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <string.h>

struct point
{
    float x;
    float y;
    char name;
};
typedef struct point Point;
void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}
float dist(Point z, Point w)
{
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}
Point mid_point(Point z, Point w)
{
    Point m;
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    m.name = 'M';
    return m;
}
int chetv(Point z)
{
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
}
void task1()
{
    Point a = (Point){ 1.f, 2.f, 'A' };
    Point b;
    b.name = 'B';
    b.x = 5;
    b.y = -3;

    put_point(a);
    printf("\n");
    put_point(b);
    printf("\ndist = %.2f\n", dist(a, b));

    Point t1, t2;

    printf("Задание 1\n");
    printf("Введите поочереди для точки 1:\nИмя точки:");
    scanf("%c", &t1.name);
    printf("\n");

    printf("Координату х:");
    scanf("%f", &t1.x);
    printf("\n");

    printf("Координату y:");
    scanf("%f", &t1.y);

    printf("\n\n");
    printf("Введите поочереди для точки 2:\nИмя точки:");
    scanf("%c", &t2.name);
    printf("\n");

    printf("Координату х:");
    scanf("%f", &t1.x);
    printf("\n");

    printf("Координату y:");
    scanf("%f", &t1.y);


    Point mid = mid_point(t1, t2);
    put_point(mid);
    printf("\nЧетверть: %d\n", chetv(mid));

    system("pause");
}

void task2()
{
    struct tm* mytime;
    time_t t;

    t = time(NULL);
    mytime = localtime(&t);

    printf("\nЗадание 2\n");
    printf("Московское время %02d:%02d:%02d \n", mytime->tm_hour, mytime->tm_min, mytime->tm_sec); //[cite: 2]
}

void task2_2(void)
{
    printf("\nЗадание 2_2\n");
    struct tm* mytime;
    time_t t;
    char buf[256];

    t = time(NULL);
    mytime = localtime(&t);

    int year = mytime->tm_year + 1900;
    int month = mytime->tm_mon + 1;
    int mday = mytime->tm_mday;
    int wday = mytime->tm_wday;
    int yday = mytime->tm_yday + 1;
    int hour = mytime->tm_hour;
    int min = mytime->tm_min;
    int sec = mytime->tm_sec;

    const char* days[] =
    {
        "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота"
    };

    const char* months[] =
    {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };

    const char* roman_months[] =
    {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };

    sprintf(buf, "%s", days[wday]);
    printf("%s\n", buf);

    sprintf(buf, "%02d.%02d.%04d", mday, month, year);
    printf("%s\n", buf);

    sprintf(buf, "%d %s", mday, months[mytime->tm_mon]);
    printf("%s\n", buf);

    sprintf(buf, "сегодня %d-й день %d года", yday, year);
    printf("%s\n", buf);

    int days_to_sun = (7 - wday) % 7;
    int k_sun = (24 * 60 - (hour * 60 + min)) / (24 * 60) + (days_to_sun > 0 ? days_to_sun - 1 : 0);
    int m_sun = (23 - hour + (60 - min) / 60) % 24;
    sprintf(buf, "до воскресенья %d дней и %d часов", k_sun, m_sun);
    printf("%s\n", buf);

    int now_sec = hour * 3600 + min * 60 + sec;
    int first_pair_sec = 9 * 3600;
    int diff_pair = now_sec - first_pair_sec;
    sprintf(buf, "с первой пары прошло %d часов %d минут", diff_pair / 3600, (diff_pair % 3600) / 60);
    printf("%s\n", buf);

    int rem_months = 12 - month;
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
    {
        days_in_month[1] = 29;
    }
    int rem_days = days_in_month[mytime->tm_mon] - mday;
    sprintf(buf, "до Нового года осталось %d месяцев и %d дней", rem_months, rem_days);
    printf("%s\n", buf);

    int pair_len = 95 * 60;
    int pos_in_pair = (now_sec - first_pair_sec) % pair_len;
    int rem_pair_sec = pair_len - pos_in_pair;
    sprintf(buf, "до конца пары %d минут и %d секунд", rem_pair_sec / 60, rem_pair_sec % 60);
    printf("%s\n", buf);

    sprintf(buf, "до конца месяца %d дней, до конца года %d месяцев", rem_days, rem_months);
    printf("%s\n", buf);

    sprintf(buf, "%s %d", roman_months[mytime->tm_mon], year);
    printf("%s\n", buf);

    const char* season;
    if (month == 12 || month <= 2) season = "зима";
    else if (month <= 5) season = "весна";
    else if (month <= 8) season = "лето";
    else season = "осень";
    sprintf(buf, "%s %02d", season, year % 100);
    printf("%s\n", buf);

    int k_season;
    const char* season_name;
    if (month >= 9 && month <= 11)
    {
        season_name = "осени";
        k_season = mday + (month == 10 ? 30 : (month == 11 ? 61 : 0));
    }
    else
    {
        season_name = "зимы";
        int is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (month == 12) k_season = mday;
        else if (month == 1) k_season = 31 + mday;
        else k_season = 31 + (is_leap ? 29 : 28) + mday;
    }
    sprintf(buf, "идет %d день %s", k_season, season_name);
    printf("%s\n", buf);
}

void task2_3(void)
{
    struct tm* mytime;
    time_t t;
    char msg[128];
    char line[81];

    t = time(NULL);
    mytime = localtime(&t);

    int width = 80;
    int len = (int)strlen(msg);
    int left = (width - len) / 2;
    int right = width - len - left;

    for (int i = 0; i < 10; i++)
    {
        if (i == 4)
        {
            for (int o = 0; o < 27; o++)
            {
                printf("*");
            }
            sprintf(msg, "Московское время %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
            printf(msg);
            for (int o = 0; o < 28; o++)
            {
                printf("*");
            }
        }
        else
        {
            for (int j = 0; j < 80; j++)
            {
                printf("*");
            }
        }
        printf("\n");
    }
}

struct MovieSession
{
    char title[100];
    char datetime[32];
    int hour;
    int minute;
    int duration_min;
    char genre[50];
    double budget;
};
void task3(void) {
    struct MovieSession sessions[5];
    int n = 5;

    for (int i = 0; i < n; i++)
    {
        printf("\nСеанс %d:\n", i + 1);
        printf("Название фильма: ");
        scanf(" %99s", sessions[i].title);
        printf("Дата сеанса: ");
        scanf(" %31s", sessions[i].datetime);
        printf("Время начала (часы минуты): ");
        scanf("%d %d", &sessions[i].hour, &sessions[i].minute);
        printf("Продолжительность (в минутах): ");
        scanf("%d", &sessions[i].duration_min);
        printf("Жанр: ");
        scanf(" %49s", sessions[i].genre);
        printf("Бюджет: ");
        scanf("%lf", &sessions[i].budget);
    }

    for (int i = 0; i < n; i++)
    {
        if ((sessions[i].hour > 18 || (sessions[i].hour == 18 && sessions[i].minute > 0)) &&
            sessions[i].duration_min > 100)
        {
            printf("%s | %s | %d мин | %s | %.2f\n",
                sessions[i].title,
                sessions[i].datetime,
                sessions[i].duration_min,
                sessions[i].genre,
                sessions[i].budget);
        }
    }
}

void main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    task1();
    task2();
    task2_2();
    task2_3();
    task3();
}