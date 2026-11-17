#include <stdio.h>
#include <cs50.h>



int main(void){
    long cardNumber = get_long("Number: ");
    int sum = 0;
    bool is_second = false;
    // Extracts the last two (2) from the cardNumber
    long copyCardNumber = cardNumber;
    int lastTwoDigits = (copyCardNumber / 100) * 10;


    int i = 0;
    while(cardNumber > 0) {
        int lastDigit = cardNumber % 10;
        int digit = 0;

        // Checker for is_second number
        if(!is_second) {
            lastDigit *= 2;

            sum += lastDigit;
            is_second = true;
        }

        else if(is_second) {
            sum += lastDigit;
            is_second = false;
        }

        cardNumber /= 10;
        i++;
    }


    if ((lastTwoDigits == 34 || lastTwoDigits == 37) && i == 15) {
        printf("AMEX\n");
    }
    else if ((lastTwoDigits >= 51 && lastTwoDigits <= 55) i == 16) {
        printf("MASTERCARD\n");
    }
    else if ((lastTwoDigits == 4) && i == 13 || i == 16) {
        printf("VISA\n");
    }
    else printf("INVALID\n");

    return 0;
}
