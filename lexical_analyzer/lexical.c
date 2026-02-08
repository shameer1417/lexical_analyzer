#include <stdio.h>  // Standard I/O functions
#include <string.h> // String handling functions like strcmp
#include <ctype.h>  // Character handling like isalpha, isdigit
#include <stdlib.h> // General utilities like exit

#define MAX 100  // Maximum size for keyword strings


char keywords[][MAX] = { 
    "auto","break","case","char","const","continue","default","do","double",
    "else","enum","extern","float","for","goto","if","int","long","register",
    "return","short","signed","sizeof","static","struct","switch","typedef",
    "union","unsigned","void","volatile","while"
}; // List of C keywords stored in a 2D array



int isKeyword(const char *word)  // Function to check if a word is a C keyword
{
    for (int i = 0; i < 32; i++) // Loop through list of 32 keywords
    {
        if (strcmp(keywords[i], word) == 0) // Compare word with each keyword
        {
            return 1; // Return true if matched
        }
    }
    return 0; // Return false if no match
}



int isDelimiter(char ch) // Function to check if a character is a delimiter
{
    const char delims[] = " \t\n,;(){}[]"; // List of delimiters

    for (int i = 0; delims[i]; i++) // Loop through delimiter array
    {
        if (ch == delims[i]) // Check if character matches delimiter
        { 
            return 1; // True if delimiter
        }
    }    
    return 0; // False otherwise
}



int isOperator(char ch)  // Function to check if character is an operator
{
    const char operators[] = "+-*/%<>=!"; // List of operators

    for (int i = 0; operators[i]; i++) // Loop through list
    {
        if (ch == operators[i]) // Compare char with operator
        { 
            return 1; // True if operator return 1
        } 
    } 
    return 0; // False otherwise return 0
}



void lexicalAnalyzer(FILE *fp) // Main lexical analyzer function
{
    char ch, buffer[50]; // ch stores each character, buffer stores token
    int i = 0; // Index for buffer

    if (fp == NULL) // Check if file opened successfully
    {
        printf("Error opening file.\n"); //prints the error in opening file message

        return; //Then return 
    }

      printf("\n----- TOKENS -----\n"); // Display the token header 


    while ((ch = fgetc(fp)) != EOF) // Read file character by character
    {
        if (ch == '/') // Detect start of comment , Skip comments
        {
            char next = fgetc(fp); // Read that next  is character

            if (next == '/') // if next is Single-line comment
            {
                while ((ch = fgetc(fp)) != '\n' && ch != EOF); // Skip till the  newline

                continue; // Move to next iteration
            } 
            else if (next == '*') // if it is Multi-line comment
            {
                while (1) 
                {
                    ch = fgetc(fp); // Read the next character

                    if (ch == EOF) // End-of-file inside comment
                    {
                        break; //then break 
                    }
                    if (ch == '*') // Check possible end of comment
                    {
                        next = fgetc(fp); // Read that next  is character

                        if (next == '/') // End of multi-line comment
                        break;

                        else 
                        ungetc(next, fp); // Put back if not '/'
                    }
                }
                continue; //continue the checking next iteration
            } 
            else 
            {
                ungetc(next, fp); // Not a comment, push back char

                printf("Operator\t%c\n", ch); // Print the single-comment slash '/'

                continue; //Then coninue to next iteration
            }
        }

        if (isalpha(ch) || ch == '_') // Identifier must start with letter or '_' , Handle identifiers and keywords
        {
            i = 0; // Reset index as zero
            buffer[i++] = ch; // Store first char in the buffer

            while (isalnum(ch = fgetc(fp)) || ch == '_') // Continue identifier
            {
                buffer[i++] = ch; // Store char in buffer
            }
            buffer[i] = '\0'; // Null-terminate string

            ungetc(ch, fp); // Push back last non-identifier char

            if (isKeyword(buffer)) // Check if keyword
            {
                printf("Keyword\t\t%s\n", buffer); //If found print it is a keyword
            }
            else
            {
                printf("Identifier\t%s\n", buffer); //Otherwise print it is a identifier
            }
            continue; //Continue to next iterarion
        }



        if (isdigit(ch)) // Start of number , Handle numbers
        {
            i = 0; // Reset index to zero
            buffer[i++] = ch; // Store first digit to buffer
            
            while (isdigit(ch = fgetc(fp))) // Continue reading digits
            {
                buffer[i++] = ch; //Store the digit to buffer
            }
            buffer[i] = '\0'; // Null-terminate the string

            ungetc(ch, fp); // Push back last non-digit

            printf("Number\t\t%s\n", buffer); //Print the number is in buffer keywords

            continue; //Continue to next iteration
        }



        if (isOperator(ch))  // Handle operators,checking operator or not
        {
            printf("Operator\t%c\n", ch); //If it is ,then print it is a operator

            continue; //Continue to next iteration
        }



        if (isDelimiter(ch)) // Handle delimiters,checking delimeter or not
        {
            if (ch != ' ' && ch != '\n' && ch != '\t') // Ignore spaces
            {
                printf("Delimiter\t%c\n", ch); //If it is print as delimeter
            }
            continue; //Continue to next iteration
        }
    }
}


int main() 
{
    FILE *fp = fopen("sample.c", "r"); // Open input file

    lexicalAnalyzer(fp); // Call lexical analyzer

    fclose(fp); // Close file

    return 0; // Exit program
}