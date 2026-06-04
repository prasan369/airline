#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

// Define constants
#define MAX_PASSPORT_LENGTH 6
#define MAX_NAME_LENGTH 15
#define MAX_EMAIL_LENGTH 256
#define MAX_DESTINATION_LENGTH 40

struct airline {
    char passport[MAX_PASSPORT_LENGTH];
    char name[MAX_NAME_LENGTH];
    char destination[MAX_DESTINATION_LENGTH];
    int seat_num;
    char email[MAX_EMAIL_LENGTH];
    struct airline *following;
};

// Function declarations
void details(struct airline *stream);
void printSeats(char seats[15]);
void seatg(struct airline *stream, struct airline *begin);
void select_destination(struct airline *stream, struct airline *begin);
void reserve(struct airline **begin);
void savefile(struct airline *stream);
void display(struct airline *stream);
void cancel(struct airline **begin);
void readfile(struct airline **begin);

int main() {
    char username[20] = "prasan";
    char password[20] = "abc";
    char pass[15];
    char user[15];
    int i;
    char ch;

    printf("\n\n\n\n\n************************************************************************************************************************");
    printf("\n\t\t\t\t                            Welcome to login page");
    printf("\n************************************************************************************************************************");

    while (1) {
        do {
            i = 0; // Reset password index
            printf("\n\n\n\t\t\t\t\tEnter userid: ");
            fgets(user, sizeof(user), stdin);
            user[strcspn(user, "\n")] = 0; // Remove newline character

            printf("\t\t\t\t\tEnter password: ");
            while ((ch = getch()) != 13) { // 13 is ASCII value of Enter key
                if (ch == 8) { // Backspace character
                    if (i > 0) {
                        printf("\b \b");
                        i--;
                    }
                } else {
                    pass[i] = ch;
                    printf("*");
                    i++;
                }
            }
            pass[i] = '\0'; // Null-terminate the password

            printf("\n");

            if (strcmp(username, user) == 0 && strcmp(password, pass) == 0) {
                printf("Login success\n\n");
                Sleep(2);
                system("cls");

                struct airline *begin = NULL;
                readfile(&begin);

                int choice;
                while (1) {
                    printf("\n\n\t*******************************************************************");
                    printf("\n\t                  AIRLINE BOOKING SYSTEM                  ");
                    printf("\n\t*******************************************************************");
                    printf("\n\n\n\t\t Please enter your choice from below (1-4):");
                    printf("\n\n\t\t 1. Reservation");
                    printf("\n\n\t\t 2. Cancel");
                    printf("\n\n\t\t 3. Records");
                    printf("\n\n\t\t 4. EXIT");
                    printf("\n\n\t\t Enter your choice :");

                    scanf("%d", &choice);
                    getchar(); // To consume the newline character left by scanf
                    system("cls");

                    switch (choice) {
                        case 1:
                            reserve(&begin);
                            break;
                        case 2:
                            cancel(&begin);
                            break;
                        case 3:
                            display(begin);
                            break;
                        case 4:
                            savefile(begin); // Save records before exiting
                            return 0;
                        default:
                            printf("\n\n\t SORRY INVALID CHOICE!");
                            printf("\n\n\t PLEASE CHOOSE FROM 1-4");
                            printf("\n\n\t Do not forget to choose from 1-4");
                    }
                    getch();
                }
            } else {
                printf("Incorrect username or password\n");
                printf("Do you want to continue[y/n]? ");
                char ch = getche();
                if (ch != 'y') {
                    return 0;
                }
            }
        } while (1);
    }

    return 0;
}

// Rest of the functions (details, printSeats, seatg, select_destination, reserve, savefile, display, cancel, readfile)

void details(struct airline *stream) {
    printf("\n\t Enter your passport number: ");
    fgets(stream->passport, MAX_PASSPORT_LENGTH, stdin);
    stream->passport[strcspn(stream->passport, "\n")] = 0; // remove newline character
    fflush(stdin);

    printf("\n\t Enter your name: ");
    fgets(stream->name, MAX_NAME_LENGTH, stdin);
    stream->name[strcspn(stream->name, "\n")] = 0; // remove newline character

    // Email validation
    while (1) {
        printf("\n\t Enter your email address: ");
        fgets(stream->email, MAX_EMAIL_LENGTH, stdin);

        // Remove newline character if present
        size_t len = strcspn(stream->email, "\n");
        if (len < MAX_EMAIL_LENGTH - 1) {
            stream->email[len] = '\0';
        } else {
            // Consume remaining input to avoid issues with next input
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }

        if (strlen(stream->email) >= 10 && strstr(stream->email, "@gmail.com") != NULL) {
            printf("Valid email address: %s\n", stream->email);
            break;
        } else {
            printf("Invalid email address. Please enter a valid email address ending with '@gmail.com'.\n");
        }
    }
}

void printSeats(char seats[15]) {
    for (int i = 0; i < 15; i++) {
        if (seats[i] != 0) {
            printf("%d ", seats[i]);
        }
    }
}

void seatg(struct airline *stream, struct airline *begin) {
    char selectedSeats[15] = {0};
    for (int i = 0; i < 15; i++) {
        selectedSeats[i] = i + 1;
    }

    struct airline *temp = begin;
    while (temp) {
        if (strcmp(temp->destination, stream->destination) == 0 && temp->seat_num >= 1 && temp->seat_num <= 15) {
            selectedSeats[temp->seat_num - 1] = 0;
        }
        temp = temp->following;
    }

    int seat;
    while (1) {
        printf("\n Available Seats: ");
        printSeats(selectedSeats);

        printf("\n\nEnter the seat number to book (1-15) or 0 to exit: ");
        scanf("%d", &seat);

        if (seat == 0) {
            return;
        } else if (seat >= 1 && seat <= 15) {
            if (selectedSeats[seat - 1] != 0) {
                selectedSeats[seat - 1] = 0;
                printf("\n\nYou have successfully booked seat number %d.\n", seat);
                stream->seat_num = seat;
                return;
            } else {
                printf("Seat %d is already reserved. Please choose another seat.\n", seat);
            }
        } else {
            printf("Invalid seat number. Please try again.\n");
        }
    }
}

void select_destination(struct airline *stream, struct airline *begin) {
    int choice;
    while (1) {
        printf("\n\t Please enter the Destination: \n\t\t1.Kathmandu\n\t\t2.Texas\n\t\t3.New York\n\t\t4.London\n\t\t5.Spain\n\t\t6.Exit");
        printf("\n\t\t Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character left by scanf

        switch (choice) {
            case 1:
                strcpy(stream->destination, "Kathmandu");
                seatg(stream, begin);
                return;
            case 2:
                strcpy(stream->destination, "Texas");
                seatg(stream, begin);
                return;
            case 3:
                strcpy(stream->destination, "New York");
                seatg(stream, begin);
                return;
            case 4:
                strcpy(stream->destination, "London");
                seatg(stream, begin);
                return;
            case 5:
                strcpy(stream->destination, "Spain");
                seatg(stream, begin);
                return;
            case 6:
                printf("\n\t Thank you for using the system!");
                exit(0);
            default:
                printf("\n\t Invalid choice! Please choose a valid option.");
        }
    }
}

void reserve(struct airline **begin) {
    struct airline *new_node = (struct airline *)malloc(sizeof(struct airline));
    if (!new_node) {
        printf("Memory allocation error!");
        return;
    }

    details(new_node);
    select_destination(new_node, *begin);

    new_node->following = NULL;
    if (*begin == NULL) {
        *begin = new_node;
    } else {
        struct airline *temp = *begin;
        while (temp->following) {
            temp = temp->following;
        }
        temp->following = new_node;
    }

    savefile(*begin); // Save records after reserving a seat
    printf("\nReservation saved successfully!\n");
}

void savefile(struct airline *stream) {
    FILE *fpointer = fopen("ok.txt", "w");
    if (!fpointer) {
        printf("\n Error in opening file!");
        return;
    }

    while (stream) {
        fprintf(fpointer, "%-6s %-15s %-40s %-15s %d\n",
                stream->passport, stream->name, stream->destination,
                stream->email, stream->seat_num);
        stream = stream->following;
    }

    printf("\n\n\t Details have been saved to a file");
    fclose(fpointer);
}

void display(struct airline *stream) {
    if (stream == NULL) {
        printf("No records found.\n");
        return;
    }

    while (stream) {
        printf("\n\n Passport Number : %-6s", stream->passport);
        printf("\n         Name : %-15s", stream->name);
        printf("\n      Email Address: %-40s", stream->email);
        printf("\n      Seat Number: A-%d", stream->seat_num);
        printf("\n     Destination: %-15s", stream->destination);
        printf("\n\n++*=====================================================*++");
        stream = stream->following;
    }
}

void cancel(struct airline **begin) {
    char passport[MAX_PASSPORT_LENGTH];
    printf("\n\nEnter passport number to delete record: ");
    fgets(passport, MAX_PASSPORT_LENGTH, stdin);
    passport[strcspn(passport, "\n")] = 0; // remove newline character

    struct airline *current = *begin, *previous = NULL;
    while (current != NULL) {
        if (strcmp(current->passport, passport) == 0) {
            if (previous == NULL) {
                *begin = current->following;
            } else {
                previous->following = current->following;
            }
            free(current);
            printf("Reservation deleted.\n");
            savefile(*begin); // Save records after canceling a reservation
            return;
        }
        previous = current;
        current = current->following;
    }
    printf("Reservation with passport number %s not found.\n", passport);
}

void readfile(struct airline **begin) {
    FILE *fpointer = fopen("ok.txt", "r");
    if (!fpointer) {
        printf("\n No existing records found.\n");
        return;
    }

    struct airline *stream = NULL;
    struct airline *new_node = NULL;

    while (1) {
        new_node = (struct airline *)malloc(sizeof(struct airline));
        if (fscanf(fpointer, "%6s %15s %40s %15s %d",
                   new_node->passport, new_node->name, new_node->destination,
                   new_node->email, &new_node->seat_num) == 5) {
            new_node->following = NULL;
            if (*begin == NULL) {
                *begin = new_node;
                stream = new_node;
            } else {
                stream->following = new_node;
                stream = new_node;
            }
        } else {
            free(new_node);
            break;
        }
    }

    fclose(fpointer);
}

