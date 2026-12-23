# KPR INSTITUTE OF ENGINEERING AND TECHNOLOGY

COIMBATORE  

DEPARTMENT OF COMPUTER SCIENCE  

C PROGRAMMING  

ASSIGNMENT NO. 2 – MINI PROJECT REPORT  

**PROJECT TITLE**

ELECTRICITY CONSUMPTION AND BILLING SYSTEM  

**Submitted by**

| S. No. | Name of the Student | Register Number |
|---|---|---|
| 1 | Sakshi Nidhi | 26CS466 |
| 2 | Siddhartha Dangi | 26CS467 |

**Submitted to**

Dr. Priyadharshini M  

Course: C Programming  

Submission Date: 23 December 2026

## ABSTRACT

The Electricity Consumption and Billing System is a menu-driven C program designed to maintain basic consumer information and calculate electricity bills from meter readings. The program allows the user to register a consumer by entering the consumer ID, name, address, previous meter reading and current meter reading. It calculates the units consumed by subtracting the previous reading from the current reading and applies a set of tariff slabs to calculate the bill amount. A fixed charge of Rs. 50 is added to every bill. The program also provides options to view all registered consumers, generate an individual electricity bill, search for a consumer and manage payment status. A high-consumption category is displayed for consumers using more than 300 units. The implementation uses an array of Consumer structures, functions, strings, loops and conditional statements. The current program keeps its records in memory during execution and does not save them to external files. It is an academic demonstration of basic consumer and electricity billing operations.

## 1. PROBLEM STATEMENT

Electricity providers need to maintain consumer details, record meter readings, calculate monthly electricity consumption and prepare bills according to the applicable tariff. They also need to identify consumers with high electricity usage and keep track of whether a bill has been paid. Performing these tasks manually for many consumers can take time and may lead to calculation or record-keeping errors. This project provides a simple menu-driven program to register consumers, calculate their consumed units, apply tariff slabs, display bills, search consumer records and update payment status.

## 2. OBJECTIVES

- To register consumers with their ID, name, address and meter readings.
- To calculate electricity consumption from previous and current meter readings.
- To calculate the bill amount using the tariff slabs included in the program.
- To add the fixed charge of Rs. 50 to the calculated energy charges.
- To display the records of all registered consumers.
- To generate an electricity bill for a selected consumer.
- To search for a consumer using the consumer ID.
- To maintain the payment status as paid or unpaid.
- To identify low, moderate and high electricity consumption based on the units used.

## 3. SOFTWARE AND HARDWARE REQUIREMENTS

**Table 1: Software and hardware requirements**

| Requirement | Details |
|---|---|
| Programming language | C |
| IDE / Compiler | Dev-C++ with GCC compiler, or another standard C compiler |
| Operating system | Windows |
| Hardware | Desktop computer or laptop |
| Memory | Basic memory sufficient to run the C compiler |
| Storage | Small amount of disk space for the source code |

## 4. C PROGRAMMING CONCEPTS USED

**Table 2: C programming concepts used**

| Concept | Use in the uploaded program |
|---|---|
| Array | The global array consumers[MAX] stores up to 100 Consumer records. |
| Structure | struct Consumer groups the consumer ID, name, address, readings, units, bill and payment status. |
| Functions | The program uses addConsumer(), viewConsumers(), generateBill(), searchConsumer(), paymentManagement(), displayMenu() and calculateBill(). |
| Strings | Character arrays store consumer names and addresses. The scanf format %[\n] reads text containing spaces. |
| Conditional statements | if, else if and else are used for meter-reading validation, tariff calculation, payment status and consumer search. |
| Loops | A do-while loop repeats the main menu. for loops search and display consumer records. |
| Operators | Arithmetic operators calculate units and bill amounts; relational and logical operators validate readings and tariff ranges. |

Note: The supplied C file does not currently implement all the mandatory concepts listed in the project problem statement. It uses an array, functions and a structure, but it does not define separate MeterReading and ElectricityBill structures, a union for meter identification, pointer-based calculation functions, file pointers, or the specified static, register, auto and extern storage-class implementations. The functions in the source are named addConsumer() and calculateBill(), rather than registerConsumer(), calculateUnits(), calculateBill() with record pointers, and generateReport(). The report describes the uploaded code as it is and does not claim that these missing features are present.

## 5. ALGORITHM

**Algorithm 1: Electricity billing system**

1. Start the program and initialize the consumer count to zero.
2. Display the electricity billing menu.
3. Read the user's choice.
4. If the user selects Register New Consumer, check whether the maximum limit of 100 consumers has been reached.
5. Read the consumer ID, name, address, previous meter reading and current meter reading.
6. Check that the previous reading is not negative and that the current reading is not less than the previous reading.
7. Calculate units consumed by subtracting the previous reading from the current reading.
8. Calculate the bill using the tariff slabs and add the fixed charge of Rs. 50. Set the payment status to unpaid and increase the consumer count.
9. If the user selects View All Consumers, display the stored consumer ID, name, units and bill for every registered consumer.
10. If the user selects Generate Electricity Bill, read a consumer ID, search for it and display the readings, units, charges, consumption category and payment status.
11. If the user selects Search Consumer, search the array using the entered consumer ID and display the matching record.
12. If the user selects Payment Management, search for the consumer, check the existing payment status and ask the user to confirm payment if the bill is unpaid.
13. Repeat the menu until the user selects Exit.
14. Stop the program.

## 7. PROGRAM DESIGN / MODULE DESCRIPTION

**main()** – Controls the program. It repeatedly displays the menu, accepts the user's choice and calls the required function using a switch statement.

**displayMenu()** – Displays the six menu options: registration, viewing records, bill generation, consumer search, payment management and exit.

**addConsumer()** – Reads consumer details and meter readings, validates the readings, calculates the consumed units and bill, and stores the new record in the consumers array.

**calculateBill()** – Calculates the energy charge according to the tariff slabs and adds the fixed charge of Rs. 50.

**viewConsumers()** – Displays the ID, name, units consumed and bill amount of all consumers registered during the current execution.

**generateBill()** – Searches for a consumer by ID and prints the consumer details, meter readings, units, energy charges, fixed charges, total bill, consumption category and payment status.

**searchConsumer()** – Searches the consumer array using the entered consumer ID and displays the matching consumer's information.

**paymentManagement()** – Checks the selected consumer's payment status and allows the user to confirm payment.

## 8. SOURCE CODE

The complete source code used for this report is the uploaded file sakshi_project.c. It is reproduced below without changing the program logic.

```c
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
```

## 9. SAMPLE INPUT AND OUTPUT

The following examples are based on the tariff calculation and menu logic in the uploaded source code. Each test case is shown as a separate example.

**Test Case 1: Register a consumer with 80 units**

```text
Enter Your Choice: 1
Enter Consumer ID: 101
Enter Consumer Name: Arun Kumar
Enter Address: Coimbatore
Enter Previous Meter Reading: 1200
Enter Current Meter Reading: 1280
Consumer registered successfully!
Units consumed = 1280 - 1200 = 80
Energy charge = 80 x Rs. 1.50 = Rs. 120.00
Fixed charge = Rs. 50.00
Total bill = Rs. 170.00
```

**Test Case 2: Generate a bill for 150 units**

```text
Enter Your Choice: 3
Enter Consumer ID: 102
Previous Reading  : 500.00
Current Reading   : 650.00
Units Consumed    : 150.00
Energy Charges    : Rs. 275.00
Fixed Charges     : Rs. 50.00
TOTAL BILL        : Rs. 325.00
Consumption Type  : MODERATE
Payment Status    : UNPAID
```

**Test Case 3: High consumption of 350 units**

```text
Previous Reading  : 1000.00
Current Reading   : 1350.00
Units Consumed    : 350.00
Energy Charges    : Rs. 1100.00
Fixed Charges     : Rs. 50.00
TOTAL BILL        : Rs. 1150.00
Consumption Type  : HIGH
```

**Test Case 4: Invalid meter readings**

```text
Enter Previous Meter Reading: 900
Enter Current Meter Reading: 850
Invalid meter readings! Consumer not registered.
```

## 10. TESTING AND VALIDATION

**Table 3: Test cases**

| Test | Input / condition | Expected result |
|---|---|---|
| 1 | Previous reading 1200 and current reading 1280 | 80 units are calculated and the bill is Rs. 170. |
| 2 | 150 units consumed | The bill is Rs. 325 and the category is MODERATE. |
| 3 | 350 units consumed | The bill is Rs. 1150 and the category is HIGH. |
| 4 | Current reading is less than previous reading | The program rejects the consumer registration. |
| 5 | Search using an existing consumer ID | The matching consumer details are displayed. |
| 6 | Search using an unknown consumer ID | The program displays Consumer not found. |
| 7 | Confirm payment with 1 | The payment status is changed to PAID. |
| 8 | Enter a menu choice outside 1 to 6 | The program displays an invalid choice message. |

The program checks that the previous meter reading is not negative and the current reading is not lower than the previous reading. It also checks whether the consumer limit has been reached. Search and bill-generation operations display an error message when the entered consumer ID is not found. The program does not currently validate every possible non-numeric input or restrict the payment confirmation input to only 0 and 1.

## 11. RESULT AND DISCUSSION

The uploaded program provides the basic functions of an electricity consumption and billing application. It registers consumers, calculates units from meter readings, applies progressive tariff slabs, adds a fixed charge, displays consumer records, generates bills, searches for consumers and manages payment status. It also classifies consumption as LOW, MODERATE or HIGH according to the number of units consumed. The records are stored in a global array while the program is running. A limitation is that the program does not save consumer details or billing records to files, so the records are lost when the program is closed. The source code also does not yet include all the additional mandatory concepts listed in the project statement.

## 12. CONCLUSION

The Electricity Consumption and Billing System demonstrates how C programming can be used to perform basic consumer record management and electricity bill calculation. The use of structures and arrays helps organize consumer information, while functions divide the program into smaller tasks. Conditional statements and loops are used for tariff calculation, validation and menu operations. The project provides a simple way to calculate electricity charges and track payment status. Further improvements can include file handling, separate meter-reading and bill structures, pointer-based calculation functions, meter identification using a union and the required storage classes.

## 13. REFERENCES

- C Programming course notes and laboratory materials provided for the course.
- E. Balagurusamy, Programming in ANSI C, McGraw Hill Education.
