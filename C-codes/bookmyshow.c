#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define theatreNos 2
#define movieNos 3
#define snackNos 3
#define drinkNos 3

struct Movie {
    char name[50];
    int totalSeats;
    int bookedSeats;
    float price;
};

struct Item {
    char name[30];
    float price;
};

struct Booking {
    char customer[50];
    char phone[20];
    char theatre[50];
    char movie[50];
    int tickets;
    float total;
};

struct Theatre {
    char name[50];
    struct Movie movies[movieNos];
};

//Function Declarations
void showTheatres(struct Theatre t[], int n);
void showMovies(struct Movie m[], int n);
void showSnacks(struct Item s[], int n);
void showDrinks(struct Item d[], int n);
void book(struct Theatre t[], int tCount,
          struct Item snacks[], struct Item drinks[],
          int sCount, int dCount);
void cancel(struct Theatre t[], int tCount);
void saveToFile(struct Booking b);

//MAIN 
int main() {

    struct Theatre theatres[theatreNos] = {
        {"Cinepolis", {
            {"Avengers: Doomsday", 100, 25, 250},
            {"The Odyssey", 80, 40, 300},
            {"Avatar: Fire and Ash", 120, 60, 300}
        }},
        {"INOX", {
            {"The Flashpoint", 90, 30, 200},
            {"Interstellar Return", 70, 20, 250},
            {"The Dark Knight Reborn", 110, 50, 280}
        }}
    };

    struct Item snacks[snackNos] = {
        {"Popcorn", 120},
        {"Burger", 200},
        {"French Fries", 90}
    };

    struct Item drinks[drinkNos] = {
        {"Coke", 80},
        {"Pepsi", 40},
        {"Water Bottle", 20}
    };

    int choice;

    do {
        printf("\n          DONT MISS THE SHOW          \n\n");
        printf("1. CHOOSE YOUR THEATRE\n");
        printf("2. BOOK YOUR TICKETS\n");
        printf("3. CANCEL YOUR TICKET\n");
        printf("4. EXIT\n");
        printf("\n");
        printf("Enter your choice(most preferred is 2): ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: showTheatres(theatres, theatreNos); break;
            case 2: book(theatres, theatreNos, snacks, drinks, snackNos, drinkNos); break;
            case 3: cancel(theatres, theatreNos); break;
            case 4: printf("\nThank you! Visit Again.\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(choice != 4);

    return 0;
}

//FUNCTIONS
void showTheatres(struct Theatre t[], int n) {
    printf("\nAvailable Theatres:\n");
    for(int i = 0; i < n; i++)
        printf("%d. %s\n", i+1, t[i].name);
}

void showMovies(struct Movie m[], int n) {
    printf("\nMovies:\n");
    for(int i = 0; i < n; i++) {
        printf("%d. %s\n", i+1, m[i].name);
        printf("   Available: %d\n", m[i].totalSeats - m[i].bookedSeats);
        printf("   Price: %.2f\n", m[i].price);
    }
}

void showSnacks(struct Item s[], int n) {
    printf("\nSnacks:\n");
    for(int i = 0; i < n; i++)
        printf("%d. %s - Rs %.2f\n", i+1, s[i].name, s[i].price);
}

void showDrinks(struct Item d[], int n) {
    printf("\nDrinks:\n");
    for(int i = 0; i < n; i++)
        printf("%d. %s - Rs %.2f\n", i+1, d[i].name, d[i].price);
}

//BOOK TICKETS
void book(struct Theatre t[], int tCount,
          struct Item snacks[], struct Item drinks[],
          int sCount, int dCount)
{
    struct Booking b;
    int th, mv, tickets;

    getchar();
    printf("\nEnter your name: ");
    fgets(b.customer, 50, stdin);
    b.customer[strcspn(b.customer, "\n")] = '\0';

    printf("Enter phone number: ");
    scanf("%s", b.phone);

    showTheatres(t, tCount);
    printf("Choose theatre: ");
    scanf("%d", &th);
    th--;

    if(th < 0 || th >= tCount) {
        printf("Invalid theatre!\n");
        return;
    }

    strcpy(b.theatre, t[th].name);

    showMovies(t[th].movies, movieNos);
    printf("Choose movie: ");
    scanf("%d", &mv);
    mv--;

    if(mv < 0 || mv >= movieNos) {
        printf("Invalid movie!\n");
        return;
    }

    strcpy(b.movie, t[th].movies[mv].name);

    printf("Enter number of tickets: ");
    scanf("%d", &tickets);

    if(tickets > (t[th].movies[mv].totalSeats - t[th].movies[mv].bookedSeats)) {
        printf("Not enough seats!\n");
        return;
    }

    t[th].movies[mv].bookedSeats += tickets;

    b.tickets = tickets;   // <---- FIXED LINE

    float ticketCost = tickets * t[th].movies[mv].price;
    float snackCost = 0, drinkCost = 0;

    showSnacks(snacks, sCount);
    int nSnack;
    printf("\nDO YOU WANT TO GRAB SOME SNAKS? ");
    scanf("%d", &nSnack);

    for(int i = 0; i < nSnack; i++) {
        int s, q;
        printf("SELECT THE SNACKS NO: ");
        scanf("%d", &s);
        printf("HOW MUCH QUANTITY: ");
        scanf("%d", &q);
        snackCost += snacks[s-1].price * q;
    }

    showDrinks(drinks, dCount);
    int nDrink;
    printf("\nFEELING THIRSTY! LOOK  SOME DRINKS ARE here? ");
    scanf("%d", &nDrink);

    for(int i = 0; i < nDrink; i++) {
        int d, q;
        printf("SELECT THE DRINK NO: ");
        scanf("%d", &d);
        printf("HOW MUCH QUANTITY: ");
        scanf("%d", &q);
        drinkCost += drinks[d-1].price * q;
    }

    b.total = ticketCost + snackCost + drinkCost;

    printf("\n--------- BILL ---------\n");
    printf("Name: %s\nPhone: %s\n", b.customer, b.phone);
    printf("Theatre: %s\nMovie: %s\n", b.theatre, b.movie);
    printf("Total: Rs %.2f\n", b.total);
    printf("\n");

    saveToFile(b);
}

//SAVE TO FILE
void saveToFile(struct Booking b) {
    FILE *fp = fopen("movie_bookings.csv", "a");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%d,%.2f\n",
            b.customer, b.phone, b.theatre, b.movie,
            b.tickets, b.total);

    fclose(fp);
    printf("\nBooking saved!\n");
}

//  CANCEL BOOKING 
void cancel(struct Theatre t[], int tCount) {

    char phone[20];
    printf("\nEnter phone number to cancel: ");
    scanf("%s", phone);

    FILE *fp = fopen("movie_bookings.csv", "r");
    FILE *tmp = fopen("temp.csv", "w");

    if(fp == NULL || tmp == NULL) {
        printf("No booking file found!\n");
        return;
    }

    struct Booking b;
    int found = 0;

    while(fscanf(fp, "%[^,],%[^,],%[^,],%[^,],%d,%f\n",
          b.customer, b.phone, b.theatre, b.movie,
          &b.tickets, &b.total) != EOF)
    {
        if(strcmp(phone, b.phone) == 0 && found == 0) {
            found = 1;
            float cancelFee = b.total * 0.10;
            float refund = b.total - cancelFee;

            printf("\nBooking found!\n");
            printf("Refund: Rs %.2f\n", refund);

            // restore seats
            for(int i = 0; i < tCount; i++) {
                for(int j = 0; j < movieNos; j++) {
                    if(strcmp(b.movie, t[i].movies[j].name) == 0)
                        t[i].movies[j].bookedSeats -= b.tickets;
                }
            }
        }
        else {
            // write all other bookings
            fprintf(tmp, "%s,%s,%s,%s,%d,%.2f\n",
                    b.customer, b.phone, b.theatre,
                    b.movie, b.tickets, b.total);
        }
    }

    fclose(fp);
    fclose(tmp);

    remove("movie_bookings.csv");
    rename("temp.csv", "movie_bookings.csv");

    if(!found)
        printf("No booking found!\n");
    else
        printf("Booking cancelled.\n");
}
