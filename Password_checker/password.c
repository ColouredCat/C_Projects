
/*
GCSE AQA 2018 Non-Exam Computer Science Assesment
A password strength checker and generator
Written by Robert Jordan
*/

//import librarys
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

//define constants
#define PSWD_SIZE 30
#define ALLOWED_CHR "!$%^&*()-_=+"

#define SQNC_SIZE 3
#define MAX_LEN 255
#define KEY_A "qwertyuiop"
#define KEY_B "asdfghjkl"
#define KEY_C "zxcvbnm"

#define MIN_SIZE 8
#define MAX_SIZE 12

//check if a charcter is an allowed symbol
int issymbol(char c){
    for (int i = 0; i < strlen(ALLOWED_CHR); i++){
        //return true if character is symbol
        if (ALLOWED_CHR[i] == c){
            return 1;
        }
    }
    //otherwise return false
    return 0;
}

char sequences[MAX_LEN][SQNC_SIZE+1];

void find_keyboard(){
    //find sequences in each keyboard row
    int len_a = strlen(KEY_A)-SQNC_SIZE+1;
    int len_b = strlen(KEY_B)-SQNC_SIZE+1;
    int len_c = strlen(KEY_C)-SQNC_SIZE+1;

    //first row
    for (int i = 0; i < len_a; i++){
        for(int s = 0; s < SQNC_SIZE; s++){
            sequences[i][s] = KEY_A[i+s];
        }
        //add null terminator
        sequences[i][SQNC_SIZE] = '\0';
    }
    //second row
    for (int i = 0; i < len_b; i++){
        for(int s = 0; s < SQNC_SIZE; s++){
            sequences[i+len_a][s] = KEY_B[i+s];
        }
        sequences[i+len_a][SQNC_SIZE] = '\0';
    }
    //third row
    for (int i = 0; i < len_c; i++){
        for(int s = 0; s < SQNC_SIZE; s++){
            sequences[i+len_a+len_b][s] = KEY_C[i+s];
        }
        sequences[i+len_a+len_b][SQNC_SIZE] = '\0';
    }

    //termainate the sequence with null
    sequences[len_a+len_b+len_c][0] = '\0';
}

int cmp_sequence(char* sequence){
    //compare the sequence to posible constecutive sequences
    for (int i = 0; i < MAX_LEN; i++){
        if (sequences[i][0] != '\0'){
            if (strcmp(sequence, sequences[i]) == 0){
                printf("%s : -5 points\n", sequence);
                return -5;
            }
        }
    }
    return 0;

}

int find_consecutive(char* password){
    //find all groups of SQNC_SIZE characters
    char sequence[SQNC_SIZE];
    int points = 0;
    char c;
    for (int i = 0; i < strlen(password)-SQNC_SIZE+1; i++){
        for(int s = 0; s < SQNC_SIZE; s++){
            c = password[i+s];
            //turn upper case into lower
            if (isupper(c)){
                c = tolower(c);
            }
            sequence[s] = c;
        }
        points += cmp_sequence(sequence);
    }
    return points;
}

char* pswd_strength(int points){
    //check the strength of the password
    if (points > 20){
        return "strong";
    } else if (points <= 0){
        return "weak";
    } else{
        return "medium";
    }
}

int point_score(char* password){
    //define flags for if a character has been found
    int upper = 0;
    int lower = 0;
    int symbol = 0;
    int digit = 0;

    //set initial points to password length
    int points = strlen(password);
    printf("Inital points: %i\n", points);

    //look for charcters that add points
    for (int i = 0; i < strlen(password); i++){
        if (isupper(password[i]) && !upper){
            points += 5;
            printf("Upper Case: +5\n");
            upper = 1;
        } else if (islower(password[i]) && !lower){
            points += 5;
            printf("Lower Case: +5\n");
            lower = 1;
        } else if (isdigit(password[i]) && !digit){
            points += 5;
            printf("Digit: +5\n");
            digit = 1;
        } else if (issymbol(password[i])  && !symbol){
            points += 5;
            printf("Allowed symbol: +5\n");
            symbol = 1;
        }
    }

    //add points for all of the above
    if(upper && lower && symbol && digit){
        points += 10;
        printf("All of the above: +10\n");
    }

    //subtract points
    if ((upper || lower) && !symbol && !digit){
        points -= 5;
        printf("Only upper or lower cases: -5\n");
    } else if (digit && !symbol && !lower && !upper){
        points -= 5;
        printf("Only digits: -5\n");
    } else if (symbol && !digit && !lower && !upper){
        points -= 5;
        printf("Only symbols: -5\n");
    }
    //find consecutive keyboard characters
    points += find_consecutive(password);

    //print overall points
    printf("Total points: %i\n", points);
    return points;
}

void check_password(){
    //get the user's password 
    char password[PSWD_SIZE];
    printf("Enter a password: ");

    //can't use scanf as doesn't detect spaces
    //or have buffer protection
    char c = 0;
    int i = 0;
    while (i < PSWD_SIZE-1){
        c = getchar();
        if (c == '\n'){
            break;
        }
        password[i] = c;
        i++;
    }
    //add a null terminater to end
    password[i] = '\0';
    int length = strlen(password);

    //loop through password
    for(int i = 0; i < length; i++){
        c = password[i];
        //check charcter is allowed symbol or alphanumeric and not space
        if (!isalnum(c) && !issymbol(c)){
            printf("Error: Password contains unalowed character(s).\n\n");
            return;
        }
    }

    //check password length
    if (length < 8){
        printf("Error: Password too short\n\n");
        return;
    } else if (length > 24){
        printf("Error: Password too long\n\n");
        return;
    }

    int points = point_score(password);
    char* strength = pswd_strength(points);
    printf("Password strength : %s\n\n", strength);
}

int randint(int min, int max){
    int n = 0;
    //regenerate the length until it is with the bounds
    while (n < min){
        n = random();
        //limit the number at max
        n = (n % max) + 1;
    }
    return n;
}

void generate_pswd(){
    char c;
    char password[MAX_SIZE+1];
    int points;
    char* strength;

    //if the password is not strong, retry
    while (strcmp("strong", strength) != 0){
        int length = randint(MIN_SIZE, MAX_SIZE);
        //generate the password
        for (int i = 0; i < length; i++){
            //generate random chars in prinatable range until one is allowed
            c = randint(32, 127);
            while (!isalnum(c) && !issymbol(c)){
                c = randint(32, 127);
            }
            password[i] = c;
        }
        //terminate with null
        password[length] = '\0';

        //calculate score and strength
        points = point_score(password);
        strength = pswd_strength(points);
    }

    //print password and strength
    printf("Password is : %s\n", password);
    printf("Strenth is : %s\n\n", strength);
}

int main_menu(){
    //print the user's options
    printf("Please select an option:\n");
    printf("1) Check Password\n");
    printf("2) Generate Password\n");
    printf("3) Quit\n");

    char option;
    int running = 1;

    //keep on trying to get the users choice 
    //until they give a valid answer 
    while (running) {
        option = getchar();
        //as we only want the first character
        //wait until a newline befor doing anything
        while('\n'!=getchar());
        if (option == '1'){
            check_password();
            running = 0;
        } else if (option == '2'){
            generate_pswd();
            running = 0;
        } else if (option == '3'){
            printf("Quiting...\n");
            return 0; //quit
        } else {
            option = '\0';
        }
    }

    return 1;
}

int main(){
    find_keyboard();
    printf("Password Generator and Strength Checker\n\n");
    //keep on running the main menu 
    //until the quit option is selected 
    while(main_menu()){}
    return 0;
}