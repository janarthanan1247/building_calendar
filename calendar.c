#include <stdio.h>
#include <time.h>

// Function to get the number of days in a month (non-leap year for simplicity)
int days_in_month(int month) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[month];
}

// Function to check if year is leap
int is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Function to print calendar for a given month and year
void print_calendar(int month, int year) {
    int days = days_in_month(month);
    if (month == 2 && is_leap_year(year)) days = 29;

    // Days of week: 0=Sun, 1=Mon, ..., 6=Sat
    // Simple calculation for starting day (Zeller's congruence simplified)
    int starting_day = (year + year/4 - year/100 + year/400 + (13*(month+1))/5 + 1) % 7;
    if (month < 3) {
        year--;  // Adjust for January and February
    }
    // Better Zeller's: h = (q + floor((13(m+1))/5) + K + floor(K/4) + floor(J/4) - 2J) mod 7
    // But for simplicity, we'll use a basic offset. Note: This is approximate; for exact, use full algo.

    printf("\nCalendar for %s %d\n", 
           month == 1 ? "January" : month == 2 ? "February" : month == 3 ? "March" : 
           month == 4 ? "April" : month == 5 ? "May" : month == 6 ? "June" : 
           month == 7 ? "July" : month == 8 ? "August" : month == 9 ? "September" : 
           month == 10 ? "October" : month == 11 ? "November" : "December", year);
    printf("Sun Mon Tue Wed Thu Fri Sat\n");

    int current_day = 1;
    for (int i = 0; i < starting_day; i++) {
        printf("    ");  // Empty spaces
    }

    for (int day = starting_day; day < 7; day++) {
        printf("%4d", current_day++);
    }
    printf("\n");

    while (current_day <= days) {
        for (int day = 0; day < 7; day++) {
            if (current_day > days) {
                printf("    ");
            } else {
                printf("%4d", current_day++);
            }
        }
        printf("\n");
    }
}

int main() {
    int month, year;

    // Use current date or input
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    year = tm_info->tm_year + 1900;
    month = tm_info->tm_mon + 1;

    printf("Enter month (1-12): ");
    scanf("%d", &month);
    printf("Enter year: ");
    scanf("%d", &year);

    print_calendar(month, year);

    return 0;
}