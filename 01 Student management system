#include <stdio.h>
struct student
{
    char name[30];
    int roll;
    float marks;
};
int main()
{
    int a;
    struct student s[50];
    int count = 0;
    int ser;
    int found = 0;
    do
    {
        printf("=========================\n");
        printf("Student Management system\n");
        printf("==========================\n");

        printf("1. Add Student\n");
        printf("2. Display Student\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit \n");

        printf("Enter your choice\n");
        scanf("%d", &a);
        switch (a)
        {
        case 1:
            if (count < 50)
            {
                printf("Enter student name\n");
                scanf("%29s", s[count].name);
                printf("Enter roll no\n");
                scanf("%d", &s[count].roll);
                printf("Enter student marks\n");
                scanf("%f", &s[count].marks);

                count++;
                printf("Student added succesfully\n");
            }
            else
            {
                printf("Maximum number of students are added\n");
            }
            break;
        case 2:
            if (count == 0)
            {
                printf("No students are added in the program\n");
            }
            else
            {
                for (int i = 0; i < count; i++)
                {
                    printf("serial no :%d", i + 1);
                    printf("Name: %s", s[i].name);
                    printf("Roll no: %d", s[i].roll);
                    printf("Marks: %f", s[i].marks);
                }
            }
            break;
        case 3:
            printf("Enter the Roll No");
            scanf("%d", &ser);
            found = 0;
            for (int j = 0; j < count; j++)
            {
                if (ser == s[j].roll)
                {
                    printf("Name: %s", s[j].name);
                    printf("Roll no: %d", s[j].roll);
                    printf("Marks: %.2f", &s[j].marks);
                    found++;
                    break;
                }
            }
            if (found == 0)
            {
                printf("Student not found !");
            }
            break;
        case 4:
            printf("Enter the roll no the student\n");
            scanf("%d", &ser);
            found = 0;
            for (int i = 0; i < count; i++)
            {
                if (ser == s[i].roll)
                {
                    printf("Enter new name: \n");
                    scanf("%29.s", s[i].name);
                    printf("Enter new marks: \n");
                    scanf("%f", s[i].marks);

                    found = 1;
                    printf("Student updated sucesfully");
                }
                if (found == 0)
                {
                    printf("Entered roll no not found");
                }
            }
            break;
        case 5:
            printf("Enter the roll number you want to delete: ");
            scanf("%d", &ser);

            found = 0;

            for (int i = 0; i < count; i++)
            {

                if (ser == s[i].roll)
                {

                    for (int j = i; j < count - 1; j++)
                    {
                        s[j] = s[j + 1];
                    }

                    count--;

                    found = 1;

                    printf("Student deleted successfully!\n");
                    break;
                }
            }

            if (found == 0)
            {
                printf("Student not found!\n");
            }

            break;
        case 6:
            printf("You have selected to Exit the program\n");
            break;
        default:
            printf("Please select a valid option\n");
        }
    } while (a != 6);
    return 0;
}
