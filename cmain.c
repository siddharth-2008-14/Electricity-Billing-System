
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Consumer
{
    int id;
    char name[50];
    char address[100];
    float previousReading;
    float currentReading;
    float units;
    float bill;
    int paid;
};

struct Consumer consumers[MAX];
int count = 0;

// Function declarations
void addConsumer();
void viewConsumers();
void generateBill();
void searchConsumer();
void paymentManagement();
void displayMenu();
float calculateBill(float units);

// Calculate electricity bill
float calculateBill(float units)
{
    float amount = 0;

    if (units <= 100)
        amount = units * 1.50;

    else if (units <= 200)
        amount = 150 + (units - 100) * 2.50;

    else if (units <= 300)
        amount = 400 + (units - 200) * 4.00;

    else
        amount = 800 + (units - 300) * 6.00;

    return amount + 50;
}

// Add new consumer
void addConsumer()
{
    if (count >= MAX)
    {
        printf("\nConsumer limit reached!\n");
        return;
    }

    printf("\n========== CONSUMER REGISTRATION ==========\n");

    printf("Enter Consumer ID: ");
    scanf("%d", &consumers[count].id);

    printf("Enter Consumer Name: ");
    scanf(" %[^\n]", consumers[count].name);

    printf("Enter Address: ");
    scanf(" %[^\n]", consumers[count].address);

    printf("Enter Previous Meter Reading: ");
    scanf("%f", &consumers[count].previousReading);

    printf("Enter Current Meter Reading: ");
    scanf("%f", &consumers[count].currentReading);

    if (consumers[count].previousReading < 0 ||
        consumers[count].currentReading < consumers[count].previousReading)
    {
        printf("\nInvalid meter readings! Consumer not registered.\n");
        return;
    }

    consumers[count].units =
        consumers[count].currentReading -
        consumers[count].previousReading;

    consumers[count].bill =
        calculateBill(consumers[count].units);

    consumers[count].paid = 0;

    count++;

    printf("\nConsumer registered successfully!\n");
}

// View all consumers
void viewConsumers()
{
    int i;

    if (count == 0)
    {
        printf("\nNo consumer records found!\n");
        return;
    }

    printf("\n================ CONSUMER RECORDS ================\n");

    printf("%-8s %-20s %-12s %-12s\n",
           "ID", "NAME", "UNITS", "BILL");

    printf("--------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-8d %-20s %-12.2f Rs.%-10.2f\n",
               consumers[i].id,
               consumers[i].name,
               consumers[i].units,
               consumers[i].bill);
    }
}

// Generate electricity bill
void generateBill()
{
    int id, i, found = 0;

    printf("\nEnter Consumer ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (consumers[i].id == id)
        {
            found = 1;

            printf("\n");
            printf("============================================\n");
            printf("          ELECTRICITY BOARD                 \n");
            printf("       CONSUMPTION AND BILLING               \n");
            printf("============================================\n");

            printf("Consumer ID       : %d\n", consumers[i].id);
            printf("Consumer Name     : %s\n", consumers[i].name);
            printf("Address           : %s\n", consumers[i].address);

            printf("--------------------------------------------\n");

            printf("Previous Reading  : %.2f\n",
                   consumers[i].previousReading);

            printf("Current Reading   : %.2f\n",
                   consumers[i].currentReading);

            printf("Units Consumed    : %.2f\n",
                   consumers[i].units);

            printf("--------------------------------------------\n");

            printf("Energy Charges    : Rs. %.2f\n",
                   consumers[i].bill - 50);

            printf("Fixed Charges     : Rs. 50.00\n");

            printf("--------------------------------------------\n");

            printf("TOTAL BILL        : Rs. %.2f\n",
                   consumers[i].bill);

            printf("--------------------------------------------\n");

            if (consumers[i].units <= 100)
                printf("Consumption Type  : LOW\n");

            else if (consumers[i].units <= 300)
                printf("Consumption Type  : MODERATE\n");

            else
                printf("Consumption Type  : HIGH\n");

            printf("Payment Status    : %s\n",
                   consumers[i].paid ? "PAID" : "UNPAID");

            printf("============================================\n");
            printf("           THANK YOU!                       \n");
            printf("============================================\n");

            break;
        }
    }

    if (!found)
        printf("\nConsumer not found!\n");
}

// Search consumer
void searchConsumer()
{
    int id, i, found = 0;

    printf("\nEnter Consumer ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (consumers[i].id == id)
        {
            printf("\nConsumer Found!\n");

            printf("ID       : %d\n", consumers[i].id);
            printf("Name     : %s\n", consumers[i].name);
            printf("Address  : %s\n", consumers[i].address);
            printf("Units    : %.2f\n", consumers[i].units);
            printf("Bill     : Rs. %.2f\n", consumers[i].bill);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nConsumer not found!\n");
}

// Payment management
void paymentManagement()
{
    int id, i, found = 0;

    printf("\nEnter Consumer ID for payment: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (consumers[i].id == id)
        {
            found = 1;

            if (consumers[i].paid == 1)
            {
                printf("\nBill is already paid!\n");
            }
            else
            {
                printf("\nConsumer Name : %s\n", consumers[i].name);
                printf("Amount Due    : Rs. %.2f\n", consumers[i].bill);

                printf("\nConfirm payment? (1 = Yes, 0 = No): ");
                scanf("%d", &consumers[i].paid);

                if (consumers[i].paid == 1)
                    printf("\nPayment successful!\n");
                else
                {
                    consumers[i].paid = 0;
                    printf("\nPayment cancelled.\n");
                }
            }

            break;
        }
    }

    if (!found)
        printf("\nConsumer not found!\n");
}

// Main menu
void displayMenu()
{
    printf("\n\n");
    printf("============================================\n");
    printf("       ELECTRICITY BILLING SYSTEM           \n");
    printf("============================================\n");

    printf(" 1. Register New Consumer\n");
    printf(" 2. View All Consumers\n");
    printf(" 3. Generate Electricity Bill\n");
    printf(" 4. Search Consumer\n");
    printf(" 5. Payment Management\n");
    printf(" 6. Exit\n");

    printf("============================================\n");
    printf(" Enter Your Choice: ");
}

// Main function
int main()
{
    int choice;

    do
    {
        displayMenu();
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addConsumer();
                break;

            case 2:
                viewConsumers();
                break;

            case 3:
                generateBill();
                break;

            case 4:
                searchConsumer();
                break;

            case 5:
                paymentManagement();
                break;

            case 6:
                printf("\nThank you for using Electricity Billing System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}

