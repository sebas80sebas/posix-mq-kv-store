#include <stdio.h>
#include "kv-store.h"

int main(int argc, char *argv[]) {
    
    char value1[] = "This is a test string";
    double V_value2[] = {1.1, 2.2, 3.3};
    struct Coord value3 = {5, 6};

    char retrieved_value1[256]; // Buffer to store the retrieved string
    double retrieved_V_value2[32]; // Buffer for retrieved values
    int retrieved_N_value2;
    struct Coord retrieved_value3;

    char modified_value1[] = "I want to modify it";
    int exists;

    // Initialize the service
    destroy();

    // Check key existence before insertion
    
    exists = exist(1);
    printf("Does key 1 exist before insertion? %d\n", exists);

    // Insert values
    set_value(1, value1, 3, V_value2, value3);
    set_value(2, value1, 3, V_value2, value3);

    // Verify existence after insertion
    exists = exist(1);
    printf("Does key 1 exist after insertion? %d\n", exists);

    // Get values stored in key 1
    if (get_value(1, retrieved_value1, &retrieved_N_value2, retrieved_V_value2, &retrieved_value3) == 0) {
        printf("Values obtained from key 1:\n");
        printf("Value1: %s\n", retrieved_value1);
        printf("N_value2: %d\n", retrieved_N_value2);
        printf("V_value2: ");
        for (int i = 0; i < retrieved_N_value2; i++) {
            printf("%lf ", retrieved_V_value2[i]);
        }
        printf("\n");
        printf("Value3: (%d, %d)\n", retrieved_value3.x, retrieved_value3.y);
    } else {
        printf("Error getting values from key 1.\n");
    }

    // Delete key 2 and verify deletion
    delete_key(2);
    exists = exist(2);
    printf("Does key 2 exist after deletion? %d\n", exists);

    // Modify key 1 and verify changes
    modify_value(1, modified_value1, 3, V_value2, value3);
    if (get_value(1, retrieved_value1, &retrieved_N_value2, retrieved_V_value2, &retrieved_value3) == 0) {
        printf("Values obtained after modifying key 1:\n");
        printf("Value1: %s\n", retrieved_value1);
    } else {
        printf("Error getting values after modifying key 1.\n");
    }
    
    // Initialize the service
    //destroy();

    return 0;
}
