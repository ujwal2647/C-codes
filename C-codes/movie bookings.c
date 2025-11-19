#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define theaternos 2
#define moviesnos 3
#define snacksnos 3
#define drinksnos 3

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
    char customerName[50];
    char phone[15];
    char theatreName[50];
    char movieName[50];
    int tickets;
    float totalAmount;
};

struct Theatre {
    char name[50];
    struct Movie movies[moviesnos];
};

void displayTheatres(struct Theatre theatres[], int n);
void displayMovies(struct Movie movies[], int n);
void displaySnacks(struct Item snacks[], int n);
void displayDrinks(struct Item drinks[], int n);
void bookTicket(struct Theatre theatres[], int tCount, struct Item snacks[], struct Item drinks[], int sCount, int dCount);
void cancelTicket(struct Theatre theatres[], int tCount);
void showSummary(struct Theatre theatres[], int tCount);
void saveBookingToFile(struct Booking booking);

int main() {
    struct Theatre theatres[theaternos] = {
        {"Cinepolis", {
            {"Avengers: Doomsday", 100, 25, 250.0},
            {"The Odyssey", 80, 40, 300.0},
            {"Avatar: Fire and Ash", 120, 60, 300.0}
        }},
        {"INOX", {
            {"The Flashpoint", 90, 30, 200.0},
            {"Interstellar Return", 70, 20, 250.0},
            {"The Dark Knight Reborn", 110, 50, 280.0}
        }}
    };

    struct Item snacks[snacksnos] = {
        {"Popcorn", 120.0},
        {"Burger", 200.0},
        {"French Fries", 90.0}
    };

    struct Item drinks[drinksnos] = {
        {"Coke", 80.0},
        {"Pepsi", 40.0},
        {"Water Bottle", 20.0}
    };

    int choice;
    do {

        printf("\n             CATCH YOUR VIBE - UJWAL MOVIE BOX        \n");
        printf("\n        1. Display Available Theatres                \n");
        printf("        2. Book Tickets (with Snacks & Drinks)       \n");
        printf("        3. Cancel Tickets (with Refund)              \n");
        printf("        4. Check Sales Summary                       \n");
        printf("        5. Exit                                      \n");
        printf("_________________________________________________________\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayTheatres(theatres, theaternos);
                break;
            case 2:
                bookTicket(theatres, theaternos, snacks, drinks, snacksnos, drinksnos);
                break;
            case 3:
                cancelTicket(theatres, theaternos);
                break;
            case 4:
                showSummary(theatres, theaternos);
                break;
            case 5:
                printf("\nThank you for using CATCH YOUR VIBE! Goodbye.\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 5);

    return 0;
}

void displayTheatres(struct Theatre theatres[], int n) {
    printf("\nAvailable Theatres:\n");
    for(int i = 0; i < n; i++) {
        printf("%d. %s\n", i+1, theatres[i].name);
    }
}

void displayMovies(struct Movie movies[], int n) {
    printf("\nAvailable Movies:\n");
    for(int i = 0; i < n; i++) {
        printf("%d. %s\n", i+1, movies[i].name);
        printf("   Total Seats: %d\n", movies[i].totalSeats);
        printf("   Booked Seats: %d\n", movies[i].bookedSeats);
        printf("   Available Seats: %d\n", movies[i].totalSeats - movies[i].bookedSeats);
        printf("   Ticket Price: Rs%.2f\n\n", movies[i].price);
    }
}

void displaySnacks(struct Item snacks[], int n) {
    printf("\nAvailable Snacks:\n");
    for(int i = 0; i < n; i++)
        printf("%d. %s - Rs%.2f\n", i+1, snacks[i].name, snacks[i].price);
}

void displayDrinks(struct Item drinks[], int n) {
    printf("\nAvailable Drinks:\n");
    for(int i = 0; i < n; i++)
        printf("%d. %s - Rs%.2f\n", i+1, drinks[i].name, drinks[i].price);
}

void bookTicket(struct Theatre theatres[], int tCount, struct Item snacks[], struct Item drinks[], int sCount, int dCount) {
    struct Booking booking;
    int theatreChoice, movieChoice, tickets;
    float totalCost = 0, snackCost = 0, drinkCost = 0;

    printf("\nEnter your name: ");
    getchar();
    fgets(booking.customerName, 50, stdin);
    booking.customerName[strcspn(booking.customerName, "\n")] = '\0';

    printf("Enter your phone number: ");
    scanf("%s", booking.phone);

    displayTheatres(theatres, tCount);
    printf("Select theatre number: ");
    scanf("%d", &theatreChoice);
    theatreChoice--;

    if(theatreChoice < 0 || theatreChoice >= tCount) {
        printf("Invalid theatre selection!\n");
        return;
    }

    strcpy(booking.theatreName, theatres[theatreChoice].name);

    displayMovies(theatres[theatreChoice].movies, moviesnos);
    printf("Select movie number: ");
    scanf("%d", &movieChoice);
    movieChoice--;

    if(movieChoice < 0 || movieChoice >= moviesnos) {
        printf("Invalid movie selection!\n");
        return;
    }

    printf("Enter number of tickets: ");
    scanf("%d", &tickets);

    if(tickets > (theatres[theatreChoice].movies[movieChoice].totalSeats - theatres[theatreChoice].movies[movieChoice].bookedSeats)) {
        printf("Not enough seats available!\n");
        return;
    }

    totalCost = tickets * theatres[theatreChoice].movies[movieChoice].price;
    theatres[theatreChoice].movies[movieChoice].bookedSeats += tickets;

    // Snacks
    displaySnacks(snacks, sCount);
    int numSnacks, snackChoice, snackQty;
    printf("\nHow many snack items do you want to add? (0 for none): ");
    scanf("%d", &numSnacks);
    for(int i = 0; i < numSnacks; i++) {
        printf("Select snack number: ");
        scanf("%d", &snackChoice);
        if(snackChoice > 0 && snackChoice <= sCount) {
            printf("Enter quantity: ");
            scanf("%d", &snackQty);
            snackCost += snacks[snackChoice - 1].price * snackQty;
        }
    }

    // Drinks
    displayDrinks(drinks, dCount);
    int numDrinks, drinkChoice, drinkQty;
    printf("\nHow many drink items do you want to add? (0 for none): ");
    scanf("%d", &numDrinks);
    for(int i = 0; i < numDrinks; i++) {
        printf("Select drink number: ");
        scanf("%d", &drinkChoice);
        if(drinkChoice > 0 && drinkChoice <= dCount) {
            printf("Enter quantity: ");
            scanf("%d", &drinkQty);
            drinkCost += drinks[drinkChoice - 1].price * drinkQty;
        }
    }

    float grandTotal = totalCost + snackCost + drinkCost;

    printf("BILL SUMMARY\n");
    printf("Name: %s\nPhone: %s\n", booking.customerName, booking.phone);
    printf("Theatre: %s\nMovie: %s\n", booking.theatreName, theatres[theatreChoice].movies[movieChoice].name);
    printf("Tickets: %d\n", tickets);
    printf("Ticket Cost: Rs%.2f\n", totalCost);
    printf("Snack Cost: Rs%.2f\n", snackCost);
    printf("Drink Cost: Rs%.2f\n", drinkCost);
    printf("TOTAL PAYABLE: Rs%.2f\n", grandTotal);
    printf("--------------------------------------------------\n");
    printf("Booking confirmed. Enjoy your movie, %s!\n", booking.customerName);

    strcpy(booking.movieName, theatres[theatreChoice].movies[movieChoice].name);
    booking.tickets = tickets;
    booking.totalAmount = grandTotal;
    saveBookingToFile(booking);
}

void saveBookingToFile(struct Booking booking) {
    FILE *fp = fopen("movie_bookings.csv", "a");
    if(fp == NULL) {
        printf("Error saving booking!\n");
        return;
    }
    fprintf(fp, "%s,%s,%s,%s,%d,%.2f\n", booking.customerName, booking.phone, booking.theatreName, booking.movieName, booking.tickets, booking.totalAmount);
    fclose(fp);
    printf("\nYOU CAN VIEW STATUS OF TICKET IN movie_bookings.csv!\n");
}

void cancelTicket(struct Theatre theatres[], int tCount) {
    char phone[15];
    printf("\nEnter your phone number to cancel booking: ");
    scanf("%s", phone);

    FILE *fp = fopen("movie_bookings.csv", "r");
    FILE *temp = fopen("temp_bookings.csv", "w");
    if(fp == NULL || temp == NULL) {
        printf("No booking records found.\n");
        return;
    }

    struct Booking booking;
    int found = 0;
    while(fscanf(fp, "%[^,],%[^,],%[^,],%[^,],%d,%f\n", booking.customerName, booking.phone, booking.theatreName, booking.movieName, &booking.tickets, &booking.totalAmount) != EOF) {
        if(strcmp(booking.phone, phone) == 0 && !found) {
            found = 1;
            printf("\nBooking found for %s (%s - %s)\n", booking.customerName, booking.theatreName, booking.movieName);
            float cancelFee = booking.totalAmount * 0.10;
            float refund = booking.totalAmount - cancelFee;
            printf("Total Amount: Rs%.2f\n", booking.totalAmount);
            printf("Cancellation Fee (10%%): Rs%.2f\n", cancelFee);
            printf("Refund Granted: Rs%.2f\n", refund);
            printf("%d ticket(s) cancelled successfully.\n", booking.tickets);

            for(int i = 0; i < tCount; i++) {
                for(int j = 0; j < moviesnos; j++) {
                    if(strcmp(booking.movieName, theatres[i].movies[j].name) == 0) {
                        theatres[i].movies[j].bookedSeats -= booking.tickets;
                        break;
                    }
                }
            }
        } else {
            fprintf(temp, "%s,%s,%s,%s,%d,%.2f\n", booking.customerName, booking.phone, booking.theatreName, booking.movieName, booking.tickets, booking.totalAmount);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("movie_bookings.csv");
    rename("temp_bookings.csv", "movie_bookings.csv");

    if(!found)
        printf("No booking found for phone number %s.\n", phone);
}

void showSummary(struct Theatre theatres[], int tCount) {
    int totalTicketsSold = 0;
    float totalRevenue = 0;

    printf("\n..............SALES SUMMARY................\n");
    for(int i = 0; i < tCount; i++) {
        printf("\n--- %s ---\n", theatres[i].name);
        for(int j = 0; j < moviesnos; j++) {
            int sold = theatres[i].movies[j].bookedSeats;
            float revenue = sold * theatres[i].movies[j].price;
            totalTicketsSold += sold;
            totalRevenue += revenue;
            printf("%s: %d tickets sold | Revenue Rs%.2f\n", theatres[i].movies[j].name, sold, revenue);
        }
    }
    printf("-------------------------------------\n");
    printf("Total Tickets Sold: %d\n", totalTicketsSold);
    printf("Total Revenue: Rs%.2f\n", totalRevenue);
}
