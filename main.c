#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LISTINGS 100
#define MAX_FAVORITES 50
#define MAX_STRING 100

typedef struct {
    int id;
    char title[MAX_STRING];
    char type[MAX_STRING];       /* house, apartment, etc. */
    double price;
    double size;                 /* in square meters */
    int rooms;
    int bathrooms;
    int parking;                 /* 1 = yes, 0 = no */
    char address[MAX_STRING];
    int sold;                    /* 1 = sold, 0 = available */
} Property;

/* ---------- utility functions ---------- */

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_screen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

void flush_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* ---------- data ---------- */

void init_sample_listings(Property listings[], int *count) {
    Property samples[] = {
        {1, "Modern Downtown Apartment", "Apartment", 250000, 85.0,  3, 1, 0, "123 Main St"},
        {2, "Suburban Family House",     "House",     450000, 200.0, 5, 3, 1, "456 Oak Ave"},
        {3, "Cozy Studio Apartment",     "Apartment", 120000, 40.0,  1, 1, 0, "789 Pine Rd"},
        {4, "Luxury Villa",              "House",     850000, 350.0, 7, 4, 1, "12 Sunset Blvd"},
        {5, "City Center Loft",          "Apartment", 310000, 95.0,  2, 1, 1, "34 River Walk"},
        {6, "Country Cottage",           "House",     280000, 130.0, 4, 2, 1, "56 Green Ln"},
        {7, "Penthouse Suite",           "Apartment", 720000, 180.0, 4, 3, 1, "78 Sky Tower"},
        {8, "Starter Home",              "House",     195000, 110.0, 3, 2, 1, "90 Maple Dr"}
    };

    *count = sizeof(samples) / sizeof(samples[0]);
    for (int i = 0; i < *count; i++) {
        listings[i] = samples[i];
        listings[i].sold = 0;
    }
}

/* ---------- display helpers ---------- */

void print_header(const char *title) {
    clear_screen();
    printf("========================================\n");
    printf("  %s\n", title);
    printf("========================================\n\n");
}

void display_property_short(const Property *p) {
    printf("  [%d] %-30s | %-10s | $%.0f\n", p->id, p->title, p->type, p->price);
}

void display_property_detail(const Property *p) {
    printf("  ID:         %d\n", p->id);
    printf("  Title:      %s\n", p->title);
    printf("  Type:       %s\n", p->type);
    printf("  Price:      $%.2f\n", p->price);
    printf("  Size:       %.1f m2\n", p->size);
    printf("  Rooms:      %d\n", p->rooms);
    printf("  Bathrooms:  %d\n", p->bathrooms);
    printf("  Parking:    %s\n", p->parking ? "Yes" : "No");
    printf("  Address:    %s\n", p->address);
}

/* ---------- search / find ---------- */

Property *find_property_by_id(Property listings[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (listings[i].id == id && !listings[i].sold)
            return &listings[i];
    }
    return NULL;
}

int is_in_favorites(int favorites[], int fav_count, int id) {
    for (int i = 0; i < fav_count; i++) {
        if (favorites[i] == id)
            return 1;
    }
    return 0;
}

/* ---------- menu: view property details ---------- */

void property_detail_menu(Property listings[], int listing_count,
                          int favorites[], int *fav_count) {
    int id;
    printf("  Enter property ID to view details (0 to go back): ");
    scanf("%d", &id);
    flush_input();

    if (id == 0) return;

    Property *p = find_property_by_id(listings, listing_count, id);
    if (!p) {
        printf("\n  Property not found or already sold.\n");
        pause_screen();
        return;
    }

    print_header("Property Details");
    display_property_detail(p);

    printf("\n  ------------------------------------\n");
    printf("  1. Add to Favorites\n");
    printf("  2. Purchase Property\n");
    printf("  0. Back\n");
    printf("  ------------------------------------\n");
    printf("  Choice: ");

    int choice;
    scanf("%d", &choice);
    flush_input();

    switch (choice) {
        case 1:
            if (is_in_favorites(favorites, *fav_count, p->id)) {
                printf("\n  Already in favorites.\n");
            } else if (*fav_count >= MAX_FAVORITES) {
                printf("\n  Favorites list is full.\n");
            } else {
                favorites[*fav_count] = p->id;
                (*fav_count)++;
                printf("\n  Added to favorites!\n");
            }
            pause_screen();
            break;
        case 2:
            p->sold = 1;
            printf("\n  Property purchased successfully! Ad removed from listings.\n");
            pause_screen();
            break;
        case 0:
            break;
        default:
            printf("\n  Invalid choice.\n");
            pause_screen();
            break;
    }
}

/* ---------- menu: browse all listings ---------- */

void browse_listings_menu(Property listings[], int count,
                          int favorites[], int *fav_count) {
    int stay = 1;
    while (stay) {
        print_header("Browse Listings");

        int found = 0;
        for (int i = 0; i < count; i++) {
            if (!listings[i].sold) {
                display_property_short(&listings[i]);
                found++;
            }
        }

        if (!found) {
            printf("  No listings available.\n");
        }

        printf("\n  ------------------------------------\n");
        printf("  1. View Property Details\n");
        printf("  0. Back to Main Menu\n");
        printf("  ------------------------------------\n");
        printf("  Choice: ");

        int choice;
        scanf("%d", &choice);
        flush_input();

        switch (choice) {
            case 1:
                property_detail_menu(listings, count, favorites, fav_count);
                break;
            case 0:
                stay = 0;
                break;
            default:
                printf("\n  Invalid choice.\n");
                pause_screen();
                break;
        }
    }
}

/* ---------- menu: search listings ---------- */

void search_menu(Property listings[], int count,
                 int favorites[], int *fav_count) {
    int stay = 1;
    while (stay) {
        print_header("Search Listings");
        printf("  1. Search by Type (House/Apartment)\n");
        printf("  2. Search by Max Price\n");
        printf("  3. Search by Min Rooms\n");
        printf("  0. Back to Main Menu\n");
        printf("  ------------------------------------\n");
        printf("  Choice: ");

        int choice;
        scanf("%d", &choice);
        flush_input();

        switch (choice) {
            case 1: {
                print_header("Search by Type");
                char type[MAX_STRING];
                printf("  Enter type (House/Apartment): ");
                fgets(type, MAX_STRING, stdin);
                type[strcspn(type, "\n")] = '\0';

                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (!listings[i].sold &&
                        strcasecmp(listings[i].type, type) == 0) {
                        display_property_short(&listings[i]);
                        found++;
                    }
                }
                if (!found) printf("  No results found.\n");

                printf("\n  1. View Property Details\n");
                printf("  0. Back\n");
                printf("  Choice: ");
                int sub;
                scanf("%d", &sub);
                flush_input();
                if (sub == 1)
                    property_detail_menu(listings, count, favorites, fav_count);
                break;
            }
            case 2: {
                print_header("Search by Max Price");
                double max_price;
                printf("  Enter maximum price: $");
                scanf("%lf", &max_price);
                flush_input();

                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (!listings[i].sold && listings[i].price <= max_price) {
                        display_property_short(&listings[i]);
                        found++;
                    }
                }
                if (!found) printf("  No results found.\n");

                printf("\n  1. View Property Details\n");
                printf("  0. Back\n");
                printf("  Choice: ");
                int sub;
                scanf("%d", &sub);
                flush_input();
                if (sub == 1)
                    property_detail_menu(listings, count, favorites, fav_count);
                break;
            }
            case 3: {
                print_header("Search by Min Rooms");
                int min_rooms;
                printf("  Enter minimum number of rooms: ");
                scanf("%d", &min_rooms);
                flush_input();

                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (!listings[i].sold && listings[i].rooms >= min_rooms) {
                        display_property_short(&listings[i]);
                        found++;
                    }
                }
                if (!found) printf("  No results found.\n");

                printf("\n  1. View Property Details\n");
                printf("  0. Back\n");
                printf("  Choice: ");
                int sub;
                scanf("%d", &sub);
                flush_input();
                if (sub == 1)
                    property_detail_menu(listings, count, favorites, fav_count);
                break;
            }
            case 0:
                stay = 0;
                break;
            default:
                printf("\n  Invalid choice.\n");
                pause_screen();
                break;
        }
    }
}

/* ---------- menu: favorites ---------- */

void favorites_menu(Property listings[], int listing_count,
                    int favorites[], int *fav_count) {
    int stay = 1;
    while (stay) {
        print_header("My Favorites");

        int found = 0;
        for (int i = 0; i < *fav_count; i++) {
            Property *p = find_property_by_id(listings, listing_count, favorites[i]);
            if (p) {
                display_property_short(p);
                found++;
            }
        }

        if (!found) {
            printf("  No favorites yet.\n");
        }

        printf("\n  ------------------------------------\n");
        printf("  1. View Property Details\n");
        printf("  2. Remove from Favorites\n");
        printf("  0. Back to Main Menu\n");
        printf("  ------------------------------------\n");
        printf("  Choice: ");

        int choice;
        scanf("%d", &choice);
        flush_input();

        switch (choice) {
            case 1:
                property_detail_menu(listings, listing_count, favorites, fav_count);
                break;
            case 2: {
                int id;
                printf("  Enter property ID to remove: ");
                scanf("%d", &id);
                flush_input();

                int removed = 0;
                for (int i = 0; i < *fav_count; i++) {
                    if (favorites[i] == id) {
                        for (int j = i; j < *fav_count - 1; j++)
                            favorites[j] = favorites[j + 1];
                        (*fav_count)--;
                        removed = 1;
                        printf("\n  Removed from favorites.\n");
                        pause_screen();
                        break;
                    }
                }
                if (!removed) {
                    printf("\n  Property not found in favorites.\n");
                    pause_screen();
                }
                break;
            }
            case 0:
                stay = 0;
                break;
            default:
                printf("\n  Invalid choice.\n");
                pause_screen();
                break;
        }
    }
}

/* ---------- main menu ---------- */

int main(int argc, char *argv[]) {
    Property listings[MAX_LISTINGS];
    int listing_count = 0;
    int favorites[MAX_FAVORITES];
    int fav_count = 0;

    init_sample_listings(listings, &listing_count);

    /* command line argument: optional greeting */
    if (argc > 1) {
        printf("Welcome, %s!\n", argv[1]);
    }

    int running = 1;
    while (running) {
        print_header("Real Estate Buying/Selling System");
        printf("  1. Browse All Listings\n");
        printf("  2. Search Listings\n");
        printf("  3. My Favorites\n");
        printf("  0. Exit\n");
        printf("\n  ------------------------------------\n");
        printf("  Choice: ");

        int choice;
        scanf("%d", &choice);
        flush_input();

        switch (choice) {
            case 1:
                browse_listings_menu(listings, listing_count, favorites, &fav_count);
                break;
            case 2:
                search_menu(listings, listing_count, favorites, &fav_count);
                break;
            case 3:
                favorites_menu(listings, listing_count, favorites, &fav_count);
                break;
            case 0:
                print_header("Goodbye!");
                printf("  Thank you for using the Real Estate System.\n\n");
                running = 0;
                break;
            default:
                printf("\n  Invalid choice. Please try again.\n");
                pause_screen();
                break;
        }
    }

    return 0;
}
