#ifndef STUDENT_H
#define STUDENT_H

typedef struct {
    char course[10];
    int minor, major, sub_total;
    char status[5];
    int grade_point;
} subject;

typedef struct {
    char roll[10];
    char name[50];
    subject subjects[5];
    int grand_total;
    float total_percentage;
    char grade[3];
    float cgpa;
} student;

void calculateSubjectTotal(subject *s);
void calculateOverall(student *st);
void assignGrade(student *st);

int isValidName(char *name);
int isValidRoll(char *roll);
int isDuplicate(char *roll, char seenRolls[][15], int count);

#endif
