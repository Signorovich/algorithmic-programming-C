#include <stdio.h>

int main() {
    int d,k;
    int month_now;
    int year_now;
    scanf("%d %d %d %d", &d, &month_now, &year_now, &k);
    
    int cnt_d = d + k;
    
    while (1) {
        int days_in_month;
        
        if (month_now == 2) { // февраль
            days_in_month = ((year_now % 400 == 0) || (year_now % 4 == 0 && year_now % 100 != 0)) ? 29 : 28;
        } else if (month_now == 4 || month_now == 6 || month_now == 9 || month_now == 11) {
            // Апрель, июнь, сентябрь, ноябрь
            days_in_month = 30;
        } else {
            // Остальные месяцы
            days_in_month = 31;
        }
        
        if (cnt_d <= days_in_month) {
            break;
        }
        
        cnt_d -= days_in_month;
        month_now++;
        
        if (month_now > 12) {
            month_now = 1;
            year_now++;
        }
    }
    
    printf("%d %d %d", cnt_d, month_now, year_now);
    return 0;
}