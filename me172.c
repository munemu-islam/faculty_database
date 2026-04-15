/*
 * Research Publication Database System
 * Department of Mechanical Engineering, BUET
 *
 * Features:
 * - Faculty management (Add/View/Delete with cascade delete)
 * - Publication management (Add/View/Delete)
 * - Search by faculty, year, type
 * - Reports (Faculty-wise, Year-wise, Type-wise)
 * - Cancel/Back option when adding faculty
 * - Pipe-separated format for TXT files
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #define CLEAR_SCREEN "cls"
#else
    #define CLEAR_SCREEN "clear"
#endif

// ==================== DATA STRUCTURES ====================

#define MAX_FACULTY 200
#define MAX_PUBLICATIONS 1000
#define MAX_NAME_LEN 100
#define MAX_TITLE_LEN 300
#define MAX_AREA_LEN 100
#define MAX_ID_LEN 10
#define MAX_TYPE_LEN 20

// Faculty structure
typedef struct {
    char id[MAX_ID_LEN];
    char fullName[MAX_NAME_LEN];
    char shortName[10];
    char designation[30];
    char researchArea[MAX_AREA_LEN];
    int pubCount;
} Faculty;

// Publication structure
typedef struct {
    char title[MAX_TITLE_LEN];
    char authorShortName[10];
    char authorID[MAX_ID_LEN];
    int year;
    char type[MAX_TYPE_LEN];
} Publication;

// Global arrays
Faculty facultyList[MAX_FACULTY];
Publication pubList[MAX_PUBLICATIONS];
int facultyCount = 0;
int pubCount = 0;

// File names
#define FACULTY_FILE "faculty.txt"
#define PUBLICATION_FILE "publications.txt"

// ==================== UTILITY FUNCTIONS ====================

void clearScreen() {
    system(CLEAR_SCREEN);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void displayHeader() {
    printf("\n========================================\n");
    printf("  RESEARCH PUBLICATION DATABASE SYSTEM\n");
    printf("  Dept. of Mechanical Engineering, BUET\n");
    printf("========================================\n");
}

void waitForUser() {
    printf("\nPress Enter to continue...");
    getchar();
}

int isValidYear(int year) {
    return (year >= 1900 && year <= 2025);
}

// ==================== FILE HANDLING (PIPE-SEPARATED FORMAT) ====================

void saveFacultyData() {
    FILE *file = fopen(FACULTY_FILE, "w");
    if (file == NULL) return;

    // Write header
    fprintf(file, "FACULTY_ID|FULL_NAME|SHORT_NAME|DESIGNATION|RESEARCH_AREA|PUB_COUNT\n");

    // Write each faculty record as pipe-separated line
    for (int i = 0; i < facultyCount; i++) {
        fprintf(file, "%s|%s|%s|%s|%s|%d\n",
                facultyList[i].id,
                facultyList[i].fullName,
                facultyList[i].shortName,
                facultyList[i].designation,
                facultyList[i].researchArea,
                facultyList[i].pubCount);
    }
    fclose(file);
}

void savePublicationData() {
    FILE *file = fopen(PUBLICATION_FILE, "w");
    if (file == NULL) return;

    // Write header
    fprintf(file, "TITLE|AUTHOR_SHORT_NAME|AUTHOR_ID|YEAR|TYPE\n");

    // Write each publication record as pipe-separated line
    for (int i = 0; i < pubCount; i++) {
        fprintf(file, "%s|%s|%s|%d|%s\n",
                pubList[i].title,
                pubList[i].authorShortName,
                pubList[i].authorID,
                pubList[i].year,
                pubList[i].type);
    }
    fclose(file);
}

void loadFacultyData() {
    FILE *file = fopen(FACULTY_FILE, "r");
    if (file == NULL) return;

    char line[500];
    // Skip header line
    fgets(line, sizeof(line), file);

    facultyCount = 0;
    while (fgets(line, sizeof(line), file) != NULL && facultyCount < MAX_FACULTY) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        // Parse pipe-separated fields
        char *token = strtok(line, "|");
        if (token) strcpy(facultyList[facultyCount].id, token);

        token = strtok(NULL, "|");
        if (token) strcpy(facultyList[facultyCount].fullName, token);

        token = strtok(NULL, "|");
        if (token) strcpy(facultyList[facultyCount].shortName, token);

        token = strtok(NULL, "|");
        if (token) strcpy(facultyList[facultyCount].designation, token);

        token = strtok(NULL, "|");
        if (token) strcpy(facultyList[facultyCount].researchArea, token);

        token = strtok(NULL, "|");
        if (token) facultyList[facultyCount].pubCount = atoi(token);

        facultyCount++;
    }
    fclose(file);
}

void loadPublicationData() {
    FILE *file = fopen(PUBLICATION_FILE, "r");
    if (file == NULL) return;

    char line[600];
    // Skip header line
    fgets(line, sizeof(line), file);

    pubCount = 0;
    while (fgets(line, sizeof(line), file) != NULL && pubCount < MAX_PUBLICATIONS) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        // Parse pipe-separated fields
        char *token = strtok(line, "|");
        if (token) strcpy(pubList[pubCount].title, token);

        token = strtok(NULL, "|");
        if (token) strcpy(pubList[pubCount].authorShortName, token);

        token = strtok(NULL, "|");
        if (token) strcpy(pubList[pubCount].authorID, token);

        token = strtok(NULL, "|");
        if (token) pubList[pubCount].year = atoi(token);

        token = strtok(NULL, "|");
        if (token) strcpy(pubList[pubCount].type, token);

        pubCount++;
    }
    fclose(file);
}

void loadAllData() {
    loadFacultyData();
    loadPublicationData();

    // Clear the screen and show a clean startup summary
    clearScreen();
    printf("\n========================================\n");
    printf("         SYSTEM INITIALIZATION\n");
    printf("========================================\n");
    printf("\nData loaded successfully.\n\n");
    printf("Total Faculty Records     : %d\n", facultyCount);
    printf("Total Publication Records : %d\n", pubCount);
    printf("\n========================================\n");

    // Pause so the user can actually see the message before the menu loads
    waitForUser();
}

void saveAllData() {
    saveFacultyData();
    savePublicationData();
}

// ==================== FACULTY SEARCH FUNCTIONS ====================

int findFacultyByID(const char *id) {
    for (int i = 0; i < facultyCount; i++)
        if (strcmp(facultyList[i].id, id) == 0) return i;
    return -1;
}

int findFacultyByShortName(const char *shortName) {
    char searchUpper[10];
    strcpy(searchUpper, shortName);
    toUpperCase(searchUpper);

    for (int i = 0; i < facultyCount; i++) {
        char facultyShort[10];
        strcpy(facultyShort, facultyList[i].shortName);
        toUpperCase(facultyShort);
        if (strcmp(facultyShort, searchUpper) == 0) return i;
    }
    return -1;
}

int findFacultyByName(const char *name) {
    char searchUpper[MAX_NAME_LEN];
    strcpy(searchUpper, name);
    toUpperCase(searchUpper);

    for (int i = 0; i < facultyCount; i++) {
        char facultyName[MAX_NAME_LEN];
        strcpy(facultyName, facultyList[i].fullName);
        toUpperCase(facultyName);
        if (strstr(facultyName, searchUpper) != NULL) return i;
    }
    return -1;
}

// ==================== FACULTY MANAGEMENT ====================

void addFaculty() {
    if (facultyCount >= MAX_FACULTY) {
        printf("Maximum faculty limit reached!\n");
        waitForUser();
        return;
    }

    clearScreen();
    displayHeader();
    printf("ADD NEW FACULTY MEMBER (Enter '0' at any time to cancel)\n");
    printf("--------------------------------------------------------\n");

    Faculty newFaculty;
    char input[MAX_NAME_LEN];

    printf("Enter Faculty ID (e.g., MEF-01): ");
    scanf("%s", input);
    clearInputBuffer();
    if (strcmp(input, "0") == 0) { printf("Operation cancelled.\n"); waitForUser(); return; }
    strcpy(newFaculty.id, input);

    if (findFacultyByID(newFaculty.id) != -1) {
        printf("Faculty ID already exists!\n");
        waitForUser();
        return;
    }

    printf("Enter Full Name: ");
    fgets(input, MAX_NAME_LEN, stdin);
    input[strcspn(input, "\n")] = 0;
    if (strcmp(input, "0") == 0) { printf("Operation cancelled.\n"); waitForUser(); return; }
    strcpy(newFaculty.fullName, input);

    printf("Enter Short Name/Initials (e.g., MHK): ");
    scanf("%s", input);
    clearInputBuffer();
    if (strcmp(input, "0") == 0) { printf("Operation cancelled.\n"); waitForUser(); return; }
    strcpy(newFaculty.shortName, input);

    printf("Enter Designation: ");
    fgets(input, 30, stdin);
    input[strcspn(input, "\n")] = 0;
    if (strcmp(input, "0") == 0) { printf("Operation cancelled.\n"); waitForUser(); return; }
    strcpy(newFaculty.designation, input);

    printf("Enter Research Area(s): ");
    fgets(input, MAX_AREA_LEN, stdin);
    input[strcspn(input, "\n")] = 0;
    if (strcmp(input, "0") == 0) { printf("Operation cancelled.\n"); waitForUser(); return; }
    strcpy(newFaculty.researchArea, input);

    newFaculty.pubCount = 0;
    facultyList[facultyCount++] = newFaculty;

    printf("\nFaculty added successfully!\n");
    waitForUser();
}

void displayAllFaculty() {
    clearScreen();
    displayHeader();
    printf("FACULTY INFORMATION\n");
    printf("%-10s %-10s %-25s %-30s %s\n", "ID", "Short", "Designation", "Research Area", "Pubs");
    for (int i = 0; i < facultyCount; i++) {
        printf("%-10s %-10s %-25s %-30s %d\n",
               facultyList[i].id, facultyList[i].shortName,
               facultyList[i].designation, facultyList[i].researchArea,
               facultyList[i].pubCount);
    }
    printf("\nTotal: %d faculty\n", facultyCount);
    waitForUser();
}

void deleteFaculty() {
    char searchStr[MAX_NAME_LEN];
    clearScreen();
    displayHeader();
    printf("DELETE FACULTY\n");
    printf("Enter Faculty ID, Short Name, or Full Name: ");
    fgets(searchStr, MAX_NAME_LEN, stdin);
    searchStr[strcspn(searchStr, "\n")] = 0;

    int idx = findFacultyByID(searchStr);
    if (idx == -1) idx = findFacultyByShortName(searchStr);
    if (idx == -1) idx = findFacultyByName(searchStr);

    if (idx == -1) {
        printf("Faculty not found!\n");
        waitForUser();
        return;
    }

    printf("\nFound: %s (%s) - %d publications\n",
           facultyList[idx].fullName, facultyList[idx].id, facultyList[idx].pubCount);
    printf("Delete? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Cancelled.\n");
        waitForUser();
        return;
    }

    // Cascade delete publications
    int deletedPubs = 0;
    for (int i = pubCount - 1; i >= 0; i--) {
        if (strcmp(pubList[i].authorID, facultyList[idx].id) == 0) {
            for (int k = i; k < pubCount - 1; k++) pubList[k] = pubList[k + 1];
            pubCount--;
            deletedPubs++;
        }
    }

    // Remove faculty
    for (int i = idx; i < facultyCount - 1; i++) facultyList[i] = facultyList[i + 1];
    facultyCount--;

    printf("Deleted faculty and %d publication(s).\n", deletedPubs);
    waitForUser();
}

// ==================== PUBLICATION MANAGEMENT ====================

void addPublication() {
    if (pubCount >= MAX_PUBLICATIONS) {
        printf("Maximum publication limit reached!\n");
        waitForUser();
        return;
    }
    if (facultyCount == 0) {
        printf("No faculty exists. Add faculty first.\n");
        waitForUser();
        return;
    }

    clearScreen();
    displayHeader();
    printf("ADD NEW PUBLICATION\n");

    char authorInput[50];
    printf("Enter Author's Short Name or ID: ");
    scanf("%s", authorInput);
    clearInputBuffer();

    int facultyIdx = findFacultyByShortName(authorInput);
    if (facultyIdx == -1) facultyIdx = findFacultyByID(authorInput);

    if (facultyIdx == -1) {
        printf("Faculty not found!\n");
        waitForUser();
        return;
    }

    Publication newPub;
    strcpy(newPub.authorShortName, facultyList[facultyIdx].shortName);
    strcpy(newPub.authorID, facultyList[facultyIdx].id);

    printf("Enter Title: ");
    fgets(newPub.title, MAX_TITLE_LEN, stdin);
    newPub.title[strcspn(newPub.title, "\n")] = 0;

    do {
        printf("Enter Year (1900-2025): ");
        scanf("%d", &newPub.year);
        clearInputBuffer();
    } while (!isValidYear(newPub.year));

    printf("Type (1.Journal 2.Conference 3.Review 4.Book): ");
    int t;
    scanf("%d", &t);
    clearInputBuffer();
    char *types[] = {"", "Journal", "Conference", "Review", "Book Chapter"};
    strcpy(newPub.type, types[t]);

    pubList[pubCount++] = newPub;
    facultyList[facultyIdx].pubCount++;

    printf("Publication added!\n");
    waitForUser();
}

void displayAllPublications() {
    clearScreen();
    displayHeader();
    if (pubCount == 0) {
        printf("No publications.\n");
        waitForUser();
        return;
    }

    printf("%-6s %-12s %-10s %-60s\n", "Year", "Type", "Author", "Title");
    for (int i = 0; i < pubCount; i++) {
        char title[61];
        strncpy(title, pubList[i].title, 58);
        title[58] = '\0';
        printf("%-6d %-12s %-10s %-60s\n",
               pubList[i].year, pubList[i].type,
               pubList[i].authorShortName, title);
    }
    printf("\nTotal: %d publications\n", pubCount);
    waitForUser();
}

void deletePublication() {
    if (pubCount == 0) {
        printf("No publications to delete.\n");
        waitForUser();
        return;
    }

    clearScreen();
    displayHeader();
    printf("DELETE PUBLICATION\n");
    printf("------------------\n");

    // First, show all publications with numbers
    printf("%-3s %-6s %-12s %-10s %-50s\n", "No.", "Year", "Type", "Author", "Title");
    for (int i = 0; i < pubCount; i++) {
        char title[51];
        strncpy(title, pubList[i].title, 48);
        title[48] = '\0';
        printf("%-3d %-6d %-12s %-10s %-50s\n",
               i+1, pubList[i].year, pubList[i].type,
               pubList[i].authorShortName, title);
    }

    printf("\nEnter publication number to delete (1-%d) or 0 to cancel: ", pubCount);
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();

    if (choice == 0) {
        printf("Deletion cancelled.\n");
        waitForUser();
        return;
    }
    if (choice < 1 || choice > pubCount) {
        printf("Invalid choice!\n");
        waitForUser();
        return;
    }

    int idx = choice - 1;
    char authorID[MAX_ID_LEN];
    strcpy(authorID, pubList[idx].authorID);

    // Confirm
    printf("\nDelete \"%s\"? (y/n): ", pubList[idx].title);
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Cancelled.\n");
        waitForUser();
        return;
    }

    // Remove publication
    for (int i = idx; i < pubCount - 1; i++) {
        pubList[i] = pubList[i + 1];
    }
    pubCount--;

    // Update faculty publication count
    int facultyIdx = findFacultyByID(authorID);
    if (facultyIdx != -1) {
        facultyList[facultyIdx].pubCount--;
    }

    printf("Publication deleted successfully!\n");
    waitForUser();
}

// ==================== SEARCH FUNCTIONS ====================

void searchByFaculty() {
    char searchStr[MAX_NAME_LEN];
    clearScreen();
    displayHeader();
    printf("Enter Faculty ID or Short Name: ");
    fgets(searchStr, MAX_NAME_LEN, stdin);
    searchStr[strcspn(searchStr, "\n")] = 0;

    int idx = findFacultyByID(searchStr);
    if (idx == -1) idx = findFacultyByShortName(searchStr);

    if (idx == -1) {
        printf("Faculty not found.\n");
        waitForUser();
        return;
    }

    printf("\n%s (%s) - Publications:\n", facultyList[idx].fullName, facultyList[idx].shortName);
    int count = 0;
    for (int i = 0; i < pubCount; i++) {
        if (strcmp(pubList[i].authorID, facultyList[idx].id) == 0) {
            printf("  %d - %s (%s)\n", pubList[i].year, pubList[i].title, pubList[i].type);
            count++;
        }
    }
    printf("\nTotal: %d publications\n", count);
    waitForUser();
}

void searchByYear() {
    int year;
    clearScreen();
    displayHeader();
    printf("Enter Year: ");
    scanf("%d", &year);
    clearInputBuffer();

    printf("\nPublications in %d:\n", year);
    int count = 0;
    for (int i = 0; i < pubCount; i++) {
        if (pubList[i].year == year) {
            printf("  %s - %s (%s)\n", pubList[i].authorShortName, pubList[i].title, pubList[i].type);
            count++;
        }
    }
    printf("\nTotal: %d publications\n", count);
    waitForUser();
}

void searchByType() {
    clearScreen();
    displayHeader();
    printf("1.Journal 2.Conference 3.Review 4.Book Chapter\n");
    printf("Select type: ");
    int t;
    scanf("%d", &t);
    clearInputBuffer();

    char *typeStr[] = {"", "Journal", "Conference", "Review", "Book Chapter"};
    printf("\n%s Publications:\n", typeStr[t]);
    int count = 0;
    for (int i = 0; i < pubCount; i++) {
        if (strcmp(pubList[i].type, typeStr[t]) == 0) {
            printf("  %d - %s by %s\n", pubList[i].year, pubList[i].title, pubList[i].authorShortName);
            count++;
        }
    }
    printf("\nTotal: %d publications\n", count);
    waitForUser();
}

// ==================== REPORT FUNCTIONS ====================

void facultyWiseReport() {
    clearScreen();
    displayHeader();
    printf("FACULTY PUBLICATION REPORT\n");
    int total = 0;
    for (int i = 0; i < facultyCount; i++) {
        printf("%-30s %-10s %d\n", facultyList[i].fullName, facultyList[i].id, facultyList[i].pubCount);
        total += facultyList[i].pubCount;
    }
    printf("\nDepartment Total: %d\n", total);
    waitForUser();
}

void yearWiseReport() {
    clearScreen();
    displayHeader();
    printf("YEAR-WISE PUBLICATION COUNT\n");
    int years[100] = {0}, yearVals[100], yearCount = 0;

    for (int i = 0; i < pubCount; i++) {
        int found = 0;
        for (int j = 0; j < yearCount; j++) {
            if (yearVals[j] == pubList[i].year) {
                years[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            yearVals[yearCount] = pubList[i].year;
            years[yearCount++] = 1;
        }
    }

    for (int i = 0; i < yearCount; i++) {
        printf("%d: %d publications\n", yearVals[i], years[i]);
    }
    waitForUser();
}

void typeWiseReport() {
    clearScreen();
    displayHeader();
    printf("PUBLICATION TYPE SUMMARY\n");
    int journal=0, conf=0, review=0, book=0;
    for (int i = 0; i < pubCount; i++) {
        if (strcmp(pubList[i].type, "Journal") == 0) journal++;
        else if (strcmp(pubList[i].type, "Conference") == 0) conf++;
        else if (strcmp(pubList[i].type, "Review") == 0) review++;
        else if (strcmp(pubList[i].type, "Book Chapter") == 0) book++;
    }
    printf("Journal: %d\nConference: %d\nReview: %d\nBook Chapter: %d\n", journal, conf, review, book);
    printf("\nTotal: %d\n", pubCount);
    waitForUser();
}

// ==================== MENU FUNCTIONS ====================

void displayMenu() {
    clearScreen();
    displayHeader();
    printf("1. Faculty Management\n");
    printf("2. Publication Management\n");
    printf("3. Search Publications\n");
    printf("4. Generate Reports\n");
    printf("0. Exit\n");
}

void facultyMenu() {
    int c;
    do {
        clearScreen();
        displayHeader();
        printf("FACULTY MENU\n1.Add 2.View 3.Delete 0.Back\nChoice: ");
        scanf("%d", &c);
        clearInputBuffer();
        if (c == 1) addFaculty();
        else if (c == 2) displayAllFaculty();
        else if (c == 3) deleteFaculty();
    } while (c != 0);
}

void publicationMenu() {
    int c;
    do {
        clearScreen();
        displayHeader();
        printf("PUBLICATION MENU\n1.Add 2.View 3.Delete 0.Back\nChoice: ");
        scanf("%d", &c);
        clearInputBuffer();
        if (c == 1) addPublication();
        else if (c == 2) displayAllPublications();
        else if (c == 3) deletePublication();
    } while (c != 0);
}

void searchMenu() {
    int c;
    do {
        clearScreen();
        displayHeader();
        printf("SEARCH MENU\n1.By Faculty 2.By Year 3.By Type 0.Back\nChoice: ");
        scanf("%d", &c);
        clearInputBuffer();
        if (c == 1) searchByFaculty();
        else if (c == 2) searchByYear();
        else if (c == 3) searchByType();
    } while (c != 0);
}

void reportsMenu() {
    int c;
    do {
        clearScreen();
        displayHeader();
        printf("REPORTS MENU\n1.Faculty-wise 2.Year-wise 3.Type-wise 0.Back\nChoice: ");
        scanf("%d", &c);
        clearInputBuffer();
        if (c == 1) facultyWiseReport();
        else if (c == 2) yearWiseReport();
        else if (c == 3) typeWiseReport();
    } while (c != 0);
}

// ==================== MAIN ====================

int main() {
    loadAllData();
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        clearInputBuffer();
        if (choice == 1) facultyMenu();
        else if (choice == 2) publicationMenu();
        else if (choice == 3) searchMenu();
        else if (choice == 4) reportsMenu();
        else if (choice == 0) {
            saveAllData();
            clearScreen();
            printf("\nProgram terminated. All saved.\n");
        }
    } while (choice != 0);
    return 0;
}
