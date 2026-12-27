#include <stdio.h>
#include <stdlib.h>

void run_Abteilung11() {
    system("Abteilung1.1\\main.exe");
}

void run_Abteilung12() {
    system("Abteilung1.2\\main.exe");
}

void run_Abteilung13() {
    system("Abteilung1.3\\main.exe");
}

void run_Abteilung14() {
    system("Abteilung1.4\\main.exe");
}

void run_Abteilung15() {
    system("Abteilung1.5\\main.exe");
}

void run_Abteilung16() {
    system("Abteilung1.6\\main.exe");
}

int main() {
    int choice;

    while (1) {
        printf("Choose program you want to start:\n");
        printf("1. Abteilung1.1(Basisimplementierung)\n");
        printf("2. Abteilung1.2(Leistungsvergleich)\n");
        printf("3. Abteilung1.3(Vergleichbarkeit)\n");
        printf("4. Abteilung1.4(Strings)\n");
        printf("5. Abteilung1.5(Verkettete Listen)\n");
        printf("6. Abteilung1.6(StdLib qsort Vergleich)\n");
        printf("0. Exit\n");

        // Unos korisničkog izbora
        printf("Input choice: ");
        /* Checking what scanf read. Left unchecked, a letter stays in the buffer and
           "choice" keeps its old value, so the menu prints itself forever. */
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            if (ch == EOF) {
                printf("\nInput ended.\n");
                return 0;
            }
            printf("Please enter a number from the list.\n");
            continue;
        }

        switch (choice) {
            case 1:
                run_Abteilung11();
            break;
            case 2:
                run_Abteilung12();
            break;
            case 3:
                run_Abteilung13();
            break;
            case 4:
                run_Abteilung14();
            break;
            case 5:
                run_Abteilung15();
            break;
            case 6:
                run_Abteilung16();
            break;
            case 0:
                printf("Exit...\n");
            return 0;
            default:
                printf("Invalid entry! Try again.\n");
        }
    }

    return 0;
}