#include <stdio.h>
#include <string.h>

void reverseString(char str[]) {
    int len = strlen(str);
    int i;
    char temp;
    
    for(i = 0; i < len/2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

char toggleBits(char ch) {
    // Toggle 2nd and 5th bits
    ch ^= (1 << 1);
    ch ^= (1 << 4);
    return ch;
}

void encodeMessage(char message[]) {
    int i;
    reverseString(message); // Step 1: Reverse
    
    for(i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]); // Step 2: Toggle bits
    }
}

void decodeMessage(char message[]) {
    int i;
    
    for(i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]); // Undo toggle
    }
    
    reverseString(message); // Restore original order
}

int main() {
    int choice;
    char message[500];

    while(1) {
        printf("\n===== TCS Secure Message System =====\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear buffer

        if(choice == 1) {
            printf("\nEnter message to encode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0;

            encodeMessage(message);
            printf("\nEncoded Message: %s\n", message);
        }
        else if(choice == 2) {
            printf("\nEnter message to decode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0;

            decodeMessage(message);
            printf("\nDecoded Message: %s\n", message);
        }
        else if(choice == 3) {
            printf("\nExiting... Stay secure!\n");
            break;
        }
        else {
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}


