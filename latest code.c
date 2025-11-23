#include <stdio.h>
#include <math.h>
#include <stdlib.h> // Used for system command in clearScreen function
#include <string.h>


// define is a preprocessor direction is is run before compilation


// Define PI for trigonometric calculations
#define PI 3.14159265358979323846
// Maximum size for static matrix arrays
#define MAX 10


// COLOR + STYLE DEFINITIONS

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define ITALIC  "\033[3m"
#define UNDER   "\033[4m"

#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"


/**
 * @brief Clears the console screen, supporting both Windows and Unix-like systems.
 */
//      Preprocessor Directive #ifdef _WIN32
//      #ifdef _WIN32 means "if defined".
//      _WIN32 is a macro automatically defined by Windows compilers.
//      Purpose: Check at compile time whether the program is being compiled on Windows.
//      If _WIN32 is defined, the next block of code is included in compilation.
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Pauses execution and waits for the user to press ENTER.
 */
void pauseScreen() {
    printf("\n" CYAN "Press ENTER to continue..." RESET);
    // Clear any previous input and wait for a single ENTER
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear until EOF or newline
    // In case buffer was already empty and the user pressed ENTER for the pause, we might need an extra getchar on some systems.
    // However, given the buffer clearing already happening throughout, the single getchar() approach is usually sufficient.
}

/**
 * @brief Prompts the user to continue the current operation.
 * @return 1 if the user chooses to continue, 0 otherwise.
 */
int askContinue(const char* operationName) {
    char choice;
    printf("\n" YELLOW "Do you want to perform another %s? (y/n) → " RESET, operationName);

    // Read first character, convert to lowercase
    if (scanf(" %c", &choice) == 1) {
        // Clear buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    } else {
        // Handle invalid input by clearing buffer and assuming 'n'
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }

    return (choice == 'y' || choice == 'Y');
}


/**
 * @brief Displays the main application menu.
 * @return The user's menu choice (1-4).
 */
int showMenu() {
    clearScreen();

    printf(CYAN BOLD);
    printf("\n══════════════════════════════════════\n");
    printf("      ADVANCED CALCULATOR\n");
    printf("══════════════════════════════════════\n");
    printf(RESET);

    printf("  1. Basic Arithmetic\n");
    printf("  2. Trigonometric Functions\n");
    printf("  3. Matrix Operations\n");
    printf("  4. Exit\n");

    printf("\n" YELLOW "Enter choice → " RESET);

    int choice;
    if (scanf("%d", &choice) != 1) {  // Check if input was a valid integer
        choice = 0; // If scanf doesn't return 1, set choice to 0 to trigger error/exit
    }

    while(getchar()!='\n'); // This consumes the newline character left in the buffer by scanf

    return choice;
}

/**
 * @brief Handles basic arithmetic operations (+, -, *, /).
 */
void basicCalculator() {
    do {
        clearScreen();
        printf(GREEN BOLD "\n──────── BASIC ARITHMETIC ────────\n\n" RESET);

        double a, b, r;
        char op;

        printf("Enter expression (e.g., 5 + 3): ");

        // Read the expression
        if (scanf("%lf %c %lf", &a, &op, &b) != 3) {   // %lf is used for reading double floating point numbers
            printf(RED "Invalid input format. Returning to menu.\n" RESET); // This check ensures all three required values were input correctly
            while(getchar()!='\n'); // Clear buffer
            pauseScreen();
            return;
        }
        // Clear buffer after successful scanf
        while(getchar()!='\n');

        switch(op) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/':
                if (b == 0) {
                    printf(RED "Error: Division by zero.\n" RESET);
                    r = NAN; // Set result to Not a Number
                    break;
                }
                r = a / b; break;
            default:
                printf(RED "Unknown operator.\n" RESET);
                r = NAN; // Set result to Not a Number
                break;
        }

        if (!isnan(r)) { // Only print result if calculation was successful
            printf(GREEN "\nResult = %.4f\n" RESET, r);
        }

    } while (askContinue("basic calculation"));

}

/**
 * @brief Handles trigonometric operations (sin, cos, tan) in degrees or radians.
 */
void trigCalculator() {
    do {
        clearScreen();
        printf(GREEN BOLD "\n────── TRIGONOMETRIC CALCULATOR ──────\n\n" RESET);

        char func[10];
        double input_angle, calculated_angle, result = NAN; 
        char unit_choice;
        const char *unit_name = ""; 
        
        printf(YELLOW "Select unit for input angle (D for Degrees / R for Radians): " RESET);
        if (scanf(" %c", &unit_choice) != 1) {
            printf(RED "Invalid unit input. Returning to menu.\n" RESET);
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        // Convert choice to uppercase
        if (unit_choice >= 'a' && unit_choice <= 'z') {
            unit_choice = unit_choice - 32;
        }
        while(getchar()!='\n'); // Clear buffer

        if (unit_choice != 'D' && unit_choice != 'R') {
            printf(RED "Invalid unit selected. Please use 'D' or 'R'. Returning to menu.\n" RESET);
            pauseScreen();
            return;
        }


        printf("Enter function and angle (e.g., sin 45): ");
        if (scanf("%s %lf", func, &input_angle) != 2) {
            printf(RED "Invalid input. Returning to menu.\n" RESET);
            while(getchar()!='\n');
            pauseScreen();
            return;
        }
        // Clear buffer after successful scanf
        while(getchar()!='\n');

        // Determine if conversion is needed and set unit name
        if (unit_choice == 'D') {
            calculated_angle = input_angle * (PI / 180.0);
            unit_name = "Degrees";
        } else { // unit_choice == 'R'
            calculated_angle = input_angle;
            unit_name = "Radians";
        }


        // Perform the calculation using the angle in radians (calculated_angle)
        if (strcmp(func,"sin") == 0) result = sin(calculated_angle);
        else if (strcmp(func,"cos") == 0) result = cos(calculated_angle);
        else if (strcmp(func,"tan") == 0) {
            
            // Check for undefined tan (odd multiples of PI/2)
            int is_undefined = 0;
            if (unit_choice == 'D') {
                // Odd multiples of 90 degrees
                if (fmod(fabs(input_angle), 90.0) < 1e-9 && fmod(fabs(input_angle), 180.0) > 1e-9) { 
                    is_undefined = 1;
                }
            } else { // Radians
                 // Check if it's close to an odd multiple of PI/2 (e.g., PI/2, 3*PI/2, etc.)
                double odd_pi_half = calculated_angle / (PI / 2.0);
                // Check if odd_pi_half is close to an odd integer (1, 3, 5, ...)
                if (fabs(fmod(odd_pi_half, 2.0) - 1.0) < 1e-9) {
                    is_undefined = 1;
                }
            }

            if (is_undefined) {
                printf(RED "tan(%.4f %s) is undefined.\n" RESET, input_angle, unit_name);
            } else {
                result = tan(calculated_angle);
            }
        }
        else {
            printf(RED "Unknown function. Use 'sin', 'cos', or 'tan'.\n" RESET);
        }

        if (!isnan(result)) {
            printf(GREEN "\n%s(%.4f %s) = %.6f\n" RESET, func, input_angle, unit_name, result);
        }

    } while (askContinue("trigonometric calculation"));
}

/**
 * @brief Performs various matrix and vector operations (Addition, Subtraction,
 * Multiplication/Dot Product, Cross Product).
 */
void matrixOperations() {
    do {
        clearScreen(); // Use the defined clearScreen
        printf(GREEN BOLD "\n──────── MATRIX OPERATIONS ────────\n\n" RESET);

        int choice;
        printf(YELLOW "Select Operation:\n" RESET);
        printf("1. Addition\n2. Subtraction\n3. Multiplication / Dot Product\n4. Cross Product (3D vectors only)\n");
        printf("Enter your choice: ");

        // Handle invalid choice input
        if (scanf("%d", &choice) != 1) {
            printf(RED "Invalid input. Returning to menu.\n" RESET);
            // Clear input buffer
            while(getchar()!='\n');
            pauseScreen(); // Use the defined pauseScreen
            return;
        }
        // Clear input buffer after reading choice
        while(getchar()!='\n');

        int r1, c1, r2, c2;
        // Declared matrices
        double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
        
        // Skip dimension/value input if MAX limit is exceeded for simplicity in this iteration
        int proceed = 1;
        if (choice >= 1 && choice <= 4) {

            // --- Input Matrix A Dimensions ---
            printf(CYAN BOLD "\n--- Matrix A ---\n" RESET);
            printf("Rows: "); scanf("%d", &r1);
            printf("Columns: "); scanf("%d", &c1);
            // Clear input buffer
            while(getchar()!='\n');

            // --- Input Matrix A Values ---
            printf("Enter elements of Matrix A (%d rows, %d columns):\n", r1, c1);
            for(int i = 0; i < r1; i++){
                for(int j = 0; j < c1; j++){
                    printf("A[%d][%d]: ", i+1, j+1);
                    if(scanf("%lf", &A[i][j]) != 1) {
                        printf(RED "Invalid input! Operation cancelled.\n" RESET);
                        while(getchar()!='\n'); proceed = 0; break;
                    }
                }
                if (!proceed) break;
            }
            if (!proceed) { pauseScreen(); continue; }
            // Clear input buffer
            while(getchar()!='\n');


            // --- Input Matrix B Dimensions ---
            printf(CYAN BOLD "\n--- Matrix B ---\n" RESET);
            printf("Rows: "); scanf("%d", &r2);
            printf("Columns: "); scanf("%d", &c2);
            // Clear input buffer
            while(getchar()!='\n');

            // --- Input Matrix B Values ---
            printf("Enter elements of Matrix B (%d rows, %d columns):\n", r2, c2);
            for(int i = 0; i < r2; i++){
                for(int j = 0; j < c2; j++){
                    printf("B[%d][%d]: ", i+1, j+1);
                    if(scanf("%lf", &B[i][j]) != 1) {
                        printf(RED "Invalid input! Operation cancelled.\n" RESET);
                        while(getchar()!='\n'); proceed = 0; break;
                    }
                }
                if (!proceed) break;
            }
            if (!proceed) { pauseScreen(); continue; }
            // Clear input buffer
            while(getchar()!='\n');
        }

        // --- Perform operation ---
        switch(choice) {
            case 1: // Addition
                if(r1 != r2 || c1 != c2) { printf(RED "Error: Dimensions must match for addition.\n" RESET); break; }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c1;j++) C[i][j] = A[i][j] + B[i][j];
                printf(GREEN "\nResult of Addition (%d x %d):\n" RESET, r1, c1);
                for(int i=0;i<r1;i++){ for(int j=0;j<c1;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 2: // Subtraction
                if(r1 != r2 || c1 != c2) { printf(RED "Error: Dimensions must match for subtraction.\n" RESET); break; }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c1;j++) C[i][j] = A[i][j] - B[i][j];
                printf(GREEN "\nResult of Subtraction (%d x %d):\n" RESET, r1, c1);
                for(int i=0;i<r1;i++){ for(int j=0;j<c1;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 3: // Multiplication / Dot Product
                if(c1 != r2) { printf(RED "Error: Columns of A must equal rows of B for multiplication (A x B).\n" RESET); break; }
                for(int i=0;i<r1;i++)
                    for(int j=0;j<c2;j++){
                        C[i][j]=0;
                        for(int k=0;k<c1;k++) C[i][j]+=A[i][k]*B[k][j];
                    }
                printf(GREEN "\nResult of Multiplication (%d x %d):\n" RESET, r1, c2);
                for(int i=0;i<r1;i++){ for(int j=0;j<c2;j++) printf("%10.3f ", C[i][j]); printf("\n"); }
                break;

            case 4: // Cross Product (3D vectors only)
                // Checks if both inputs are 1x3 vectors
                if(!(r1==1 && r2==1 && c1==3 && c2==3)) {
                    printf(RED "Error: Cross product requires two 1x3 vectors.\n" RESET); break;
                }
                // Cross product C = A x B
                C[0][0] = A[0][1]*B[0][2] - A[0][2]*B[0][1];
                C[0][1] = A[0][2]*B[0][0] - A[0][0]*B[0][2];
                C[0][2] = A[0][0]*B[0][1] - A[0][1]*B[0][0];

                printf(GREEN "\nCross Product Result (1 x 3):\n" RESET);
                for(int j=0;j<3;j++) printf("%10.3f ", C[0][j]);
                printf("\n");
                break;

            default:
                printf(RED "Invalid choice.\n" RESET);
                break;
        }

    } while (askContinue("matrix operation"));
}

/**
 * @brief Main execution loop.
 */
int main() {
    int choice;

    do {
        choice = showMenu();

        switch (choice) {
            case 1:
                basicCalculator();
                break;
            case 2:
                trigCalculator();
                break;
            case 3:
                matrixOperations();
                break;
            case 4:
                clearScreen();
                printf(CYAN "\nThank you for using the Advanced Terminal Calculator!\n\n" RESET);
                break;
            default:
                clearScreen();
                printf(RED "\nInvalid choice. Please select 1, 2, 3, or 4.\n" RESET);
                // No need to clear buffer here, as showMenu handled it
                pauseScreen();
                break;
        }
    } while (choice != 4);

    return 0;
}