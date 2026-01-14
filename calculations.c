#include <string.h>
#include "student.h"


int getPoints(int total) 
{
    if (total >= 90) return 10;
    if (total >= 85) return 9;
    if (total >= 75) return 8;
    if (total >= 65) return 7;
    if (total >= 60) return 6;
    if (total >= 55) return 5;
    if (total >= 50) return 4;
    return 0;
}

void calculateSubjectTotal(subject *s) 
{
    s->sub_total = s->minor + s->major;
    s->grade_point = getPoints(s->sub_total);
    
    if (s->sub_total >= 50) strcpy(s->status, "Pass");
    else strcpy(s->status, "Fail");
}

void calculateOverall(student *st) 
{
    int totalPointsEarned = 0;
    int totalCredits = 20;  
    int creditsPerSub = 4;
    
    st->grand_total = 0; 

    for (int i = 0; i < 5; i++) 
    {
        st->grand_total += st->subjects[i].sub_total;
        totalPointsEarned += (st->subjects[i].grade_point * creditsPerSub);
    }

    st->cgpa = (float)totalPointsEarned / totalCredits;
    st->total_percentage = ((float)st->grand_total / 500.0) * 100.0;
}

void assignGrade(student *st)  
{
    float p = st->total_percentage; 
    
    if (p >= 90)      strcpy(st->grade, "O");
    else if (p >= 85) strcpy(st->grade, "A+");
    else if (p >= 75) strcpy(st->grade, "A");
    else if (p >= 65) strcpy(st->grade, "B+");
    else if (p >= 60) strcpy(st->grade, "B");
    else if (p >= 55) strcpy(st->grade, "C");
    else if (p >= 50) strcpy(st->grade, "D");
    else              strcpy(st->grade, "F"); 
}
