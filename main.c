#include <stdio.h>
#include <stdlib.h>
#define FILE_NAME "horses.txt"
// Structure
typedef struct {
    int id;
    char name[50];
    char breed[30];
    int age;
    float weight;
    char healthStatus[30];
} Horse;
// Global Pointer
Horse *horses = NULL;
int count = 0;
// Search Function
int searchHorse(int id) {
    Horse *ptr = horses;
    for (int i = 0; i < count; i++) {
        if (ptr->id == id) {
            return i;
        }
        ptr++;
    }

    return -1;
}
// Add Horse Function
void addHorse() {
    int id;
    printf("\nEnter Horse ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    if (searchHorse(id) != -1) {
        printf("This ID already exists!\n");
        return;
    }
    Horse *temp = (Horse*)malloc((count + 1) * sizeof(Horse));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    // Copy old data
    for (int i = 0; i < count; i++) {
        *(temp + i) = *(horses + i);
    }
    // Free old memory
    free(horses);
    horses = temp;
    // Add new horse
    horses[count].id = id;
    printf("Enter Horse Name: ");
    scanf(" %49[^\n]", horses[count].name);
    printf("Enter Horse Breed: ");
    scanf(" %29[^\n]", horses[count].breed);
    printf("Enter Horse Age: ");
    if (scanf("%d", &horses[count].age) != 1) {
        printf("Invalid age!\n");
        return;
    }
    printf("Enter Horse Weight: ");
    if (scanf("%f", &horses[count].weight) != 1) {
        printf("Invalid weight!\n");
        return;
    }
    printf("Enter Health Status: ");
    scanf(" %29[^\n]", horses[count].healthStatus);
    count++;
    printf("\nHorse added successfully!\n");
}
// Display All Horses
void displayHorses() {
    if (count == 0) {
        printf("\nNo horses available!\n");
        return;
    }
    Horse *ptr = horses;
    printf("\n========== HORSE LIST ==========\n");
    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", ptr->id);
        printf("Name: %s\n", ptr->name);
        printf("Breed: %s\n", ptr->breed);
        printf("Age: %d Years\n", ptr->age);
        printf("Weight: %.2f KG\n", ptr->weight);
        printf("Health: %s\n", ptr->healthStatus);
        ptr++;
    }
}
// Search Horse
void searchHorseMenu() {
    int id;
    printf("\nEnter Horse ID: ");
    scanf("%d", &id);
    int index = searchHorse(id);
    if (index == -1) {
        printf("\nHorse not found!\n");
    }
    else {
        Horse *ptr = horses + index;
        printf("\n========== HORSE FOUND ==========\n");
        printf("ID: %d\n", ptr->id);
        printf("Name: %s\n", ptr->name);
        printf("Breed: %s\n", ptr->breed);
        printf("Age: %d Years\n", ptr->age);
        printf("Weight: %.2f KG\n", ptr->weight);
        printf("Health: %s\n", ptr->healthStatus);
    }
}
// Update Horse
void updateHorse() {

    int id;

    printf("\nEnter Horse ID to update: ");
    scanf("%d", &id);

    int index = searchHorse(id);

    if (index == -1) {
        printf("\nHorse not found!\n");
        return;
    }

    Horse *ptr = horses + index;

    printf("Enter New Name: ");
    scanf(" %49[^\n]", ptr->name);

    printf("Enter New Breed: ");
    scanf(" %29[^\n]", ptr->breed);

    printf("Enter New Age: ");
    scanf("%d", &ptr->age);

    printf("Enter New Weight: ");
    scanf("%f", &ptr->weight);

    printf("Enter New Health Status: ");
    scanf(" %29[^\n]", ptr->healthStatus);

    printf("\nHorse updated successfully!\n");
}
// Delete Horse
void deleteHorse() {
    int id;
    printf("\nEnter Horse ID to delete: ");
    scanf("%d", &id);
    int index = searchHorse(id);
    if (index == -1) {
        printf("\nHorse not found!\n");
        return;
    }
    // Shift elements using pointers
    for (int i = index; i < count - 1; i++) {
        *(horses + i) = *(horses + i + 1);
    }
    count--;
    if (count == 0) {
        free(horses);
        horses = NULL;
    }
    printf("\nHorse deleted successfully!\n");
}
// Save Data to Text File
void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL) {
        printf("\nError opening file!\n");
        return;
    }
    fprintf(fp, "========================================\n");
    fprintf(fp, "          HORSE STABLE RECORD\n");
    fprintf(fp, "========================================\n\n");
    for (int i = 0; i < count; i++) {

        fprintf(fp, "Horse ID:       %d\n", horses[i].id);
        fprintf(fp, "Horse Name:     %s\n", horses[i].name);
        fprintf(fp, "Horse Breed:    %s\n", horses[i].breed);
        fprintf(fp, "Horse Age:      %d Years\n", horses[i].age);
        fprintf(fp, "Horse Weight:   %.2f KG\n", horses[i].weight);
        fprintf(fp, "Health Status:  %s\n", horses[i].healthStatus);
        fprintf(fp, "\n----------------------------------------\n\n");
    }
    fprintf(fp, "========================================\n");
    fprintf(fp, "             END OF RECORDS\n");
    fprintf(fp, "========================================\n");
    fclose(fp);
    printf("\nData saved successfully in horses.txt!\n");
}
// Load Data from Text File
void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("\nNo previous data found.\n");
        return;
    }
    char line[150];
    Horse h;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Read Horse ID
        if (sscanf(line, "Horse ID: %d", &h.id) != 1) {
            continue;
        }
        // Read Horse Name
        if (fgets(line, sizeof(line), fp) == NULL ||
            sscanf(line, "Horse Name: %49[^\n]", h.name) != 1)
            break;
        // Read Horse Breed
        if (fgets(line, sizeof(line), fp) == NULL ||
            sscanf(line, "Horse Breed: %29[^\n]", h.breed) != 1)
            break;
        // Read Horse Age
        if (fgets(line, sizeof(line), fp) == NULL ||
            sscanf(line, "Horse Age: %d Years", &h.age) != 1)
            break;
        // Read Horse Weight
        if (fgets(line, sizeof(line), fp) == NULL ||
            sscanf(line, "Horse Weight: %f KG", &h.weight) != 1)
            break;
        // Read Health Status
        if (fgets(line, sizeof(line), fp) == NULL ||
            sscanf(line, "Health Status: %29[^\n]", h.healthStatus) != 1)
            break;
        // Check duplicate ID
        if (searchHorse(h.id) != -1) {
            continue;
        }
        // Allocate new memory
        Horse *temp = (Horse*)malloc(
            (count + 1) * sizeof(Horse)
        );
        if (temp == NULL) {
            printf("Memory allocation failed!\n");
            break;
        }
        // Copy old data
        for (int i = 0; i < count; i++) {
            *(temp + i) = *(horses + i);
        }
        // Add loaded horse
        *(temp + count) = h;
        // Free old memory
        free(horses);
        horses = temp;
        count++;
    }

    fclose(fp);
    printf("\nData loaded successfully!\n");
}
// Main Function
int main() {
    int choice;
    loadFromFile();
    do {
        printf("\n");
        printf("====================================\n");
        printf("     HORSE STABLE MANAGEMENT\n");
        printf("====================================\n");
        printf("1. Add New Horse\n");
        printf("2. Display All Horses\n");
        printf("3. Search for a Horse\n");
        printf("4. Update Horse Information\n");
        printf("5. Delete Horse\n");
        printf("6. Save Data\n");
        printf("7. Exit\n");
        printf("====================================\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");
            break;
        }
        switch (choice) {
            case 1:
                addHorse();
                break;
            case 2:
                displayHorses();
                break;
            case 3:
                searchHorseMenu();
                break;
            case 4:
                updateHorse();
                break;

            case 5:
                deleteHorse();
                break;

            case 6:
                saveToFile();
                break;

            case 7:
                saveToFile();

                free(horses);
                horses = NULL;

                printf("\nThank you for using Horse Stable Management!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
