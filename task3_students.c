#include <stdio.h>
#include <stdlib.h>
#define FILE_NAME "students.dat"

struct Student {
    int roll;
    char name[50];
    float marks;
};

int readInt(const char *msg) {
    int x;
    printf("%s", msg);
    if (scanf("%d", &x) != 1) {
        printf("Invalid input\n");
        exit(1);
    }
    return x;
}

void readDetails(struct Student *s) {
    printf("Name: ");
    scanf(" %49[^\n]", s->name);
    printf("Marks: ");
    if (scanf("%f", &s->marks) != 1) {
        printf("Invalid input\n");
        exit(1);
    }
}

void show(struct Student s) {
    printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
}

int findStudent(int roll, struct Student *s) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return 0;
    while (fread(s, sizeof(*s), 1, fp) == 1) {
        if (s->roll == roll) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addStudent(void) {
    struct Student s = {0}, old;
    s.roll = readInt("Roll number: ");
    if (findStudent(s.roll, &old)) {
        printf("This roll number already exists\n");
        return;
    }
    readDetails(&s);

    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Cannot open file\n");
        return;
    }
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Record added\n");
}

void displayAll(void) {
    struct Student s;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp != NULL) {
        while (fread(&s, sizeof(s), 1, fp) == 1) {
            show(s);
            count++;
        }
        fclose(fp);
    }
    if (count == 0)
        printf("No records\n");
}

void searchStudent(void) {
    struct Student s;
    if (findStudent(readInt("Roll number: "), &s))
        show(s);
    else
        printf("Record not found\n");
}

/* Copies all records to a new file, changing or skipping one of them */
void modifyStudent(int deleteIt) {
    struct Student s;
    int roll = readInt("Roll number: ");
    if (!findStudent(roll, &s)) {
        printf("Record not found\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (fp == NULL || temp == NULL) {
        printf("Cannot open file\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (s.roll == roll) {
            if (deleteIt)
                continue;
            readDetails(&s);
        }
        fwrite(&s, sizeof(s), 1, temp);
    }
    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    printf(deleteIt ? "Record deleted\n" : "Record updated\n");
}

int main(void) {
    while (1) {
        printf("\n1.Add  2.Delete  3.Update  4.Search  5.Display  6.Exit\n");
        switch (readInt("Choice: ")) {
            case 1: addStudent(); break;
            case 2: modifyStudent(1); break;
            case 3: modifyStudent(0); break;
            case 4: searchStudent(); break;
            case 5: displayAll(); break;
            case 6: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
