#include <stdio.h>
#include <string.h>
#include "student.h"

int main() 
{
    FILE *fptr = fopen("input.txt", "r");
    FILE *fptr_o = fopen("output.txt", "w");
    char buffer[100];
    
    char seenRolls[100][15];
    int seenCount = 0;
    
    int studentcount = 0;
    float sumPercent = 0.0;
    float highPercent = 0.0;
    float lowPercent = 100.0;
    
    int countO = 0, countAp = 0, countA = 0, countBp = 0;
    int countB = 0, countC = 0, countD = 0, countF = 0;
    
    student s;

    if (fptr == NULL || fptr_o == NULL) 
    {
        printf("Error: File opening failed.\n");
        return 1;
    }

    
    fprintf(fptr_o, "%-4s %-12s %-20s %-4s %-4s %-4s %-4s %-4s %-7s %-7s %-5s\n",
            "SNo", "Roll No", "Name", "S1", "S2", "S3", "S4", "S5", "Total", "Grade", "CGPA");
    fprintf(fptr_o, "--------------------------------------------------------------------------------------\n"); // heading names of the output table

    
    while (fgets(buffer, sizeof(buffer), fptr)) 
    {
        if (buffer[0] == '\n' || buffer[0] == '\r') continue;
        
        int hasError = 0;

        
        sscanf(buffer, "%s", s.roll);  // first line reading - roll no
        if (!isValidRoll(s.roll)) 
        {
            printf("Error: Roll %s has special characters. Skipping.\n", s.roll);
            hasError = 1;
        }
        if (isDuplicate(s.roll, seenRolls, seenCount)) 
        {
            printf("Error: Roll %s is a duplicate. Skipping.\n", s.roll);
            hasError = 1;
        }
       
        if (fgets(s.name, sizeof(s.name), fptr)) // 2nd line reading - name
        {
            int len = strlen(s.name);
            if (len > 0 && s.name[len - 1] == '\n') 
            {
                s.name[len - 1] = '\0';
            }
            if (!isValidName(s.name)) 
            {
                printf("Error: Name '%s' contains digits or symbols. Skipping.\n", s.name);
                hasError = 1;
            }
        }

        
        for (int i = 0; i < 5; i++) // for reading subject name and marks
        {
            if (fgets(buffer, sizeof(buffer), fptr)) 
            {
             sscanf(buffer, "%s %d %d", s.subjects[i].course,&s.subjects[i].minor, &s.subjects[i].major);
             if (s.subjects[i].minor < 0 || s.subjects[i].minor > 40 ||s.subjects[i].major < 0 || s.subjects[i].major > 60) 
             {
                    printf("Error: Marks out of range for %s. Skipping.\n", s.name);
                    hasError = 1;
             }          
                        
                calculateSubjectTotal(&s.subjects[i]); // for subject wise marks
            }
        }
        
        if (hasError) 
        {
            printf("Please fix input.txt for the student above and try again.\n\n");
            continue;
        }
        
        strcpy(seenRolls[seenCount++], s.roll);
        studentcount++;




        
        calculateOverall(&s);
        assignGrade(&s);

        float currentP = s.total_percentage;  // for calculating avg percent
        sumPercent = sumPercent + currentP;
        
        if (currentP > highPercent) // for highest percent in class
        {
         highPercent = currentP;
        }
        
        if (currentP < lowPercent)  // for lowest percent in class
        {
         lowPercent = currentP;
        }

        


        if (strcmp(s.grade, "O") == 0) countO++;           // for counting no of students in each grade
        else if (strcmp(s.grade, "A+") == 0) countAp++;
        else if (strcmp(s.grade, "A") == 0) countA++;
        else if (strcmp(s.grade, "B+") == 0) countBp++;
        else if (strcmp(s.grade, "B") == 0) countB++;
        else if (strcmp(s.grade, "C") == 0) countC++;
        else if (strcmp(s.grade, "D") == 0) countD++;
        else if (strcmp(s.grade, "F") == 0) countF++;


        
        fprintf(fptr_o, "%-4d %-12s %-20s %-4d %-4d %-4d %-4d %-4d %-7d %-7s %-5.2f\n",
                studentcount, s.roll, s.name, 
                s.subjects[0].sub_total, s.subjects[1].sub_total, 
                s.subjects[2].sub_total, s.subjects[3].sub_total, 
                s.subjects[4].sub_total, s.grand_total, s.grade, s.cgpa);
    }
    
    if(studentcount > 0)
    {
     float avgPercent = sumPercent / studentcount;
    fprintf(fptr_o, "--------------------------------------------------------------------------------------\n");
        fprintf(fptr_o, "CLASS SUMMARY:\n");
        fprintf(fptr_o, "Total Students      : %d\n", studentcount);
        fprintf(fptr_o, "Average Percentage  : %.2f%%\n", avgPercent);
        fprintf(fptr_o, "Highest Percentage  : %.2f%%\n", highPercent);
        fprintf(fptr_o, "Lowest Percentage   : %.2f%%\n", lowPercent);
        fprintf(fptr_o, "--------------------------------------------------------------------------------------\n");
    }
    

    fprintf(fptr_o, "GRADE DISTRIBUTION:\n");
    fprintf(fptr_o, "----------------------------------\n");
    fprintf(fptr_o, "Grade O  : %d\n", countO);
    fprintf(fptr_o, "Grade A+ : %d\n", countAp);
    fprintf(fptr_o, "Grade A  : %d\n", countA);
    fprintf(fptr_o, "Grade B+ : %d\n", countBp);
    fprintf(fptr_o, "Grade B  : %d\n", countB);
    fprintf(fptr_o, "Grade C  : %d\n", countC);
    fprintf(fptr_o, "Grade D  : %d\n", countD);
    fprintf(fptr_o, "Grade F  : %d\n", countF);
    fprintf(fptr_o, "----------------------------------\n");

    fclose(fptr);
    fclose(fptr_o);
    printf("Successfully processed %d students.\n", studentcount);
    return 0;
}
