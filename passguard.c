#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* FUNCTION DECLARATIONS */
int checkLength(char p[]);
void checkLetters(char p[], int *u, int *l);
void checkOther(char p[], int *d, int *s);
int calculateScore(int length, int u, int l, int d, int s);
void displayStrength(int score, char strength[]);
int checkRepeated(char p[]);
void suggestion(int length, int u, int l, int d, int s, int r);
int isCommon(char p[]);
int countReports();
void saveReport(int length, int score, char strength[],
                int u, int l, int d, int s, int r, int c);
void viewReports();
void analyzePassword();
void generatePassword();
void checkCommonPassword();
void searchReports();
void viewStatistics();
void securityTips();

/* MODULE 1: Check password length */
int checkLength(char p[])
{
    if (strlen(p) >= 8)
        return 1;
    else
        return 0;
}

/* MODULE 2: Check uppercase and lowercase */
void checkLetters(char p[], int *u, int *l)
{
    int i;

    for (i = 0; p[i] != '\0'; i++)
    {
        if (p[i] >= 'A' && p[i] <= 'Z')
            *u = 1;

        if (p[i] >= 'a' && p[i] <= 'z')
            *l = 1;
    }
}

/* MODULE 3: Check digits and special characters */
void checkOther(char p[], int *d, int *s)
{
    int i;

    for (i = 0; p[i] != '\0'; i++)
    {
        if (p[i] >= '0' && p[i] <= '9')
            *d = 1;
        else if (!((p[i] >= 'A' && p[i] <= 'Z') ||
                   (p[i] >= 'a' && p[i] <= 'z')))
            *s = 1;
    }
}

/* MODULE 4: Calculate password score */
int calculateScore(int length, int u, int l, int d, int s)
{
    int score = 0;

    if (length >= 8)
        score++;

    if (u)
        score++;
    if (l)
        score++;

    if (d)
        score++;

    if (s)
        score++;

    return score;
}

/* MODULE 5: Determine password strength */
void displayStrength(int score, char strength[])
{
    if (score == 0)
        strcpy(strength, "VERY WEAK");

    else if (score == 1)
        strcpy(strength, "WEAK");

    else if (score <= 3)
        strcpy(strength, "MEDIUM");

    else if (score == 4)
        strcpy(strength, "STRONG");

    else
        strcpy(strength, "VERY STRONG");
}

/* MODULE 6: Check repeated characters */
int checkRepeated(char p[])
{
    int i;

    for (i = 0; p[i] != '\0' && p[i + 1] != '\0' && p[i + 2] != '\0'; i++)
    {
        if (p[i] == p[i + 1] && p[i + 1] == p[i + 2])
            return 1;
    }
    return 0;
}

/* MODULE 7: Display password suggestions */
void suggestion(int length, int u, int l, int d, int s, int r)
{
    printf("\nSuggestions:\n");

    if (length < 8)
        printf("- Increase password length\n");

    if (!u)
        printf("- Add uppercase letters\n");

    if (!l)
        printf("- Add lowercase letters\n");

    if (!d)
        printf("- Add numbers\n");

    if (!s)
        printf("- Add special characters\n");

    if (r)
        printf("- Avoid repeated characters\n");

    if (length >= 8 && u && l && d && s && !r)
        printf("- No suggestions needed\n");
}

/* MODULE 8: Check common passwords */
int isCommon(char p[])
{
    char common[][20] =
    {
        "123456",
        "password",
        "123456789",
        "qwerty",
        "admin",
        "111111",
        "abc123",
        "password123",
        "welcome",
        "iloveyou"
    };
    int i;

    for (i = 0; i < 10; i++)
    {
        if (strcmp(p, common[i]) == 0)
            return 1;
    }
    return 0;
}

/* MODULE 9: Count saved reports */
int countReports()
{
    FILE *fp;
    char line[200];
    int count = 0;

    fp = fopen("password_data.txt", "r");

    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strstr(line, "Report Number:") != NULL)
            count++;
    }

    fclose(fp);
    return count;
}

/* MODULE 10: Save analysis report */
void saveReport(int length, int score, char strength[],
                int u, int l, int d, int s, int r, int c)
{
    FILE *fp;
    time_t now;
    int number;

    number = countReports() + 1;
    now = time(NULL);

    fp = fopen("password_data.txt", "a");

    if (fp == NULL)
    {
        printf("\nUnable to open file!");
        return;
    }

    fprintf(fp, "\n================================\n");
    fprintf(fp, "Report Number: %d\n", number);
    fprintf(fp, "Date: %s", ctime(&now));
    fprintf(fp, "Password Length: %d\n", length);
    fprintf(fp, "Score: %d/5\n", score);
    fprintf(fp, "Strength: %s\n", strength);
    fprintf(fp, "Common Password: %s\n", c ? "YES" : "NO");
    fprintf(fp, "Repeated Characters: %s\n", r ? "YES" : "NO");
    fprintf(fp, "================================\n");

    fclose(fp);

    printf("\nReport saved successfully!");
}

/* MODULE 11: View saved reports */
void viewReports()
{
    FILE *fp;
    char line[200];

    fp = fopen("password_data.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo saved reports found!");
        return;
    }

    printf("\n========== SAVED REPORTS ==========\n");

    while (fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);

    fclose(fp);
}

/* MODULE 12: Analyze password */
void analyzePassword()
{
    char p[100], strength[20];
    int u = 0, l = 0, d = 0, s = 0;
    int length, score, r, c;

    printf("\nEnter password to analyze: ");
    fgets(p, sizeof(p), stdin);
    p[strcspn(p, "\n")] = '\0';

    length = strlen(p);

    checkLetters(p, &u, &l);
    checkOther(p, &d, &s);

    score = calculateScore(length, u, l, d, s);
    displayStrength(score, strength);

    r = checkRepeated(p);
    c = isCommon(p);

    printf("\n========== PASSWORD REPORT ==========");
    printf("\nLength: %d", length);
    printf("\nScore: %d/5", score);
    printf("\nStrength: %s", strength);

    printf("\nCommon Password: %s", c ? "YES" : "NO");
    printf("\nRepeated Characters: %s", r ? "YES" : "NO");

    if (c)
        printf("\nWARNING: This is a commonly used password!");

    suggestion(length, u, l, d, s, r);

    printf("\n=====================================");

    saveReport(length, score, strength, u, l, d, s, r, c);
}

/* MODULE 13: Generate strong password */
void generatePassword()
{
    char password[13];
    char characters[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789@#$%&*!";
    int i, size;

    size = strlen(characters);

    for (i = 0; i < 12; i++)
    {
        password[i] = characters[rand() % size];
    }
    password[12] = '\0';

    printf("\n====== GENERATED PASSWORD ======");
    printf("\nYour Password: %s", password);
    printf("\nPassword Length: 12");
    printf("\n================================");
    printf("\nKeep this password private!");
}

/* MODULE 14: Common password checker */
void checkCommonPassword()
{
    char p[100];

    printf("\nEnter password to check: ");
    fgets(p, sizeof(p), stdin);
    p[strcspn(p, "\n")] = '\0';

    if (isCommon(p))
        printf("\nWARNING: Common password detected!");
    else
        printf("\nThis password is not in our common password list.");
}

/* MODULE 15: Search saved reports */
void searchReports()
{
    FILE *fp;
    char line[200];
    int search, found = 0, current = 0;

    fp = fopen("password_data.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo saved reports found!");
        return;
    }

    printf("\nEnter report number to search: ");
    scanf("%d", &search);
    getchar();

    printf("\n========== SEARCH RESULT ==========\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strstr(line, "Report Number:") != NULL)
        {
            sscanf(line, "Report Number: %d", &current);
            found = (current == search);
        }

        if (found)
        {
            printf("%s", line);

            if (strstr(line, "================================") != NULL)
                break;
        }
    }

    if (!found)
        printf("Report not found!");

    fclose(fp);
}

/* MODULE 16: View password statistics */
void viewStatistics()
{
    FILE *fp;
    char line[200];
    int total = 0, weak = 0, medium = 0;
    int strong = 0, veryWeak = 0, veryStrong = 0;

    fp = fopen("password_data.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo statistics available!");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strstr(line, "Strength:") != NULL)
        {
            total++;

            if (strstr(line, "VERY WEAK"))
                veryWeak++;

            else if (strstr(line, "VERY STRONG"))
                veryStrong++;

            else if (strstr(line, "WEAK"))
                weak++;

            else if (strstr(line, "MEDIUM"))
                medium++;

            else if (strstr(line, "STRONG"))
                strong++;
        }
    }

    fclose(fp);

    printf("\n======= PASSWORD STATISTICS =======");
    printf("\nTotal Analyzed: %d", total);
    printf("\nVery Weak: %d", veryWeak);
    printf("\nWeak: %d", weak);
    printf("\nMedium: %d", medium);
    printf("\nStrong: %d", strong);
    printf("\nVery Strong: %d", veryStrong);
    printf("\n===================================");
}

/* MODULE 17: Display security tips */
void securityTips()
{
    char tips[][100] =
    {
        "Use at least 12 characters in passwords.",
        "Never share your passwords with others.",
        "Avoid using your name or birth date.",
        "Use different passwords for different accounts.",
        "Enable two-factor authentication.",
        "Avoid common words and number patterns.",
        "Never save passwords on public computers.",
        "Change passwords if an account is compromised."
    };
    int i;

    printf("\n======= PASSWORD SECURITY TIPS =======\n");

    for (i = 0; i < 8; i++)
    {
        printf("\n%d. %s", i + 1, tips[i]);
    }

    printf("\n======================================");
}

/* MAIN FUNCTION */
int main()
{
    int choice;

    srand(time(NULL));

    do
    {
        printf("\n\n================================");
        printf("\n          PASSGUARD");
        printf("\n   SMART PASSWORD SECURITY SYSTEM");
        printf("\n================================");

        printf("\n\n1. Analyze Password");
        printf("\n2. Generate Strong Password");
        printf("\n3. Check Common Passwords");
        printf("\n4. View Saved Reports");
        printf("\n5. Search Password Reports");
        printf("\n6. View Password Statistics");
        printf("\n7. Security Tips");
        printf("\n8. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                analyzePassword();
                break;

            case 2:
                generatePassword();
                break;

            case 3:
                checkCommonPassword();
                break;

            case 4:
                viewReports();
                break;

            case 5:
                searchReports();
                break;

            case 6:
                viewStatistics();
                break;

            case 7:
                securityTips();
                break;

            case 8:
                printf("\nThank you for using PASSGUARD!");
                break;

            default:
                printf("\nInvalid choice! Try again.");
        }

    } while (choice != 8);

    return 0;
}
