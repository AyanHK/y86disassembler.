//u2674266@unimail.hud.ac.uk//
//Ayan Hassan//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

// This is an array of register mnemonics in Y86 from 0-15//
const char *register_names[] = //the pointer shows that each entry in the array has a character //
{
    "%rax",
    "%rcx",
    "%rdx",
    "%rbx",
    "%rsp",
    "%rbp",
    "%rsi",
    "%rdi",
    "%r8",
    "%r9",
    "%r10",
    "%r11",
    "%r12",
    "%r13",
    "%r14",
    "UNKNOWN_REGISTER" 
};
// the function declaration before the main function// 
int convertStrToByteCode(char *str, unsigned char inst[], int size);

// this function reads 8 bytes from an  instruction and converts it into a 64 bit integer //
uint64_t readImmediate(unsigned char instruction[], int start)
{
    uint64_t value = 0; // we will build the integer in this variable//

    for (int i = 0; i < 8; i++) //loop runs 8 times//
    {
        value |= ((uint64_t)instruction[start + i]) << (i * 8);//we typecast the entire function to 64bit integer//
    }                                                          //then we bit switch to 8 positions to the left //
                                                               // we use the assignment operator to combine the shifted byte with existing value//

    return value;
}
//the main function//
int main(int argc, char **argv)//argc remebre how many argumnets , argv remembers  them as strings//
{
    FILE *pFile = NULL; //pointer to a file ,initialy null as its not pointing to an opened file yet // 

    char buffer[22]; // creates an array of 22 characters to temporarily store the lines read from the file //
                     // only 22 because y86 is operating on 10 bytes and every byte has 2 hexa character ,one new line and one null terminator//
    if (argc < 2)//if less than 2 argumnets are passed //
    {
        pFile = fopen("./test1.txt", "r");//open the default file // 
    }
    else
    {
        pFile = fopen(argv[1], "r"); // otherwise open whatever is given // 
    }

    if (pFile == NULL) 
    {
        printf("Error opening test file, please make sure it exists.\n");
        return 1;
    }
    //This function reads a text from the file and stores it in an array //
    while (fgets(buffer, 22, pFile) != NULL) //!=null because we want to keep reading until we are finished //
    {
        // This array stores the instruction bytes,10 is the max size //
        unsigned char instruction[10] = {0};

        int instructionSize =
            convertStrToByteCode(buffer, instruction, 10); // calling the prototype function //

        if (instructionSize <= 0 || instructionSize > 10) // if there are too many bytes//
        {
            continue;
        }

        // Extract opcode
        int opcode = instruction[0];

        //we divide one byte into two 4 bits registers //
        //ra stores the left value so we shift it 4 places to the right and put 0fx in between the earlier bit to prevent leak//
        int rA = (instruction[1] >> 4) & 0xF; 
        int rB = instruction[1] & 0xF;//rb is already the rioghtmost value we just use 0fx tp prevent leak//

        uint64_t immediate;
        int64_t displacement;

        switch (opcode) // the switch function gives answers case vise //
        {
            // Halt
            case 0x00:
                printf("halt\n");
                break;

            // No operation
            case 0x10:
                printf("nop\n");
                break;

            // Register-to-register move
            case 0x20:
                printf("rrmovq %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            // Conditional moves
            case 0x21:
                printf("cmovle %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x22:
                printf("cmovl %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x23:
                printf("cmove %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x24:
                printf("cmovne %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x25:
                printf("cmovge %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x26:
                printf("cmovg %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            // Immediate-to-register move
            case 0x30:
                immediate = readImmediate(instruction, 2);//here we call the older fucntion we start at 2 due to the byte structure indexing//

                printf("irmovq $%" PRId64 ", %s\n",
                       (int64_t)immediate,
                       register_names[rB]);
                break;

            // Register-to-memory move
            case 0x40:
                displacement =
                    (int64_t)readImmediate(instruction, 2);

                printf("rmmovq %s, %" PRId64 "(%s)\n",
                       register_names[rA],
                       displacement,
                       register_names[rB]);
                break;

            // Memory-to-register move
            case 0x50:
                displacement =
                    (int64_t)readImmediate(instruction, 2);// we call this function to reconstrcut the 8 bit statement //

                printf("mrmovq %" PRId64 "(%s), %s\n",
                       displacement,
                       register_names[rB],
                       register_names[rA]);
                break;

            // Arithmetic operations
            case 0x60:
                printf("addq %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x61:
                printf("subq %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x62:
                printf("andq %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            case 0x63:
                printf("xorq %s, %s\n",
                       register_names[rA],
                       register_names[rB]);
                break;

            // Unconditional and conditional jumps
            case 0x70:
                immediate = readImmediate(instruction, 1);// since its a jmp instruction we use start point as 1 //
                printf("jmp %" PRIu64 "\n", immediate);    // as jmp functions have a destination adress // 
                break;

            case 0x71:
                immediate = readImmediate(instruction, 1);
                printf("jle %" PRIu64 "\n", immediate);
                break;

            case 0x72:
                immediate = readImmediate(instruction, 1);
                printf("jl %" PRIu64 "\n", immediate);
                break;

            case 0x73:
                immediate = readImmediate(instruction, 1);
                printf("je %" PRIu64 "\n", immediate);
                break;

            case 0x74:
                immediate = readImmediate(instruction, 1);
                printf("jne %" PRIu64 "\n", immediate);
                break;

            case 0x75:
                immediate = readImmediate(instruction, 1);
                printf("jge %" PRIu64 "\n", immediate);
                break;

            case 0x76:
                immediate = readImmediate(instruction, 1);
                printf("jg %" PRIu64 "\n", immediate);
                break;

            // Call
            case 0x80:
                immediate = readImmediate(instruction, 1);//the call function tranfers a procedure to a destination and has a return adrees so that the execution retruns//
                printf("call %" PRIu64 "\n", immediate);
                break;

            // Return
            case 0x90:
                printf("ret\n");
                break;

            // Push register
            case 0xA0:
                printf("pushq %s\n",
                       register_names[rA]);
                break;

            // Pop register
            case 0xB0:
                printf("popq %s\n",
                       register_names[rA]);
                break;

            // Unknown instruction
            default:
                printf("TODO: undisassembled opcode and operands\n");
                break;
        }
    }

    fclose(pFile);

    return 0;
}


/****************************************************************************
N.B. You do not need to modify or work in this function.

Description:
This function converts a line of machine code read from the text file
into machine byte code.
The machine code is stored in an unsigned char array.
****************************************************************************/

//note for reader // 

// Hey .This was the given code .I have not modified it just understood it and made some comments .//

int convertStrToByteCode(char *str, unsigned char inst[], int size)//prototype function//
{
    int numHexDigits = 0;
    char *endstr;

    numHexDigits = strlen(str); // getting the length//

    int byteCount = 0;

    endstr = str;

    while (*endstr != '\n' && *endstr != '\0') //as long as a charactyer is not a null terminator or a new line character run//
    {
        char byteValue[3];

        byteValue[0] = *endstr;
        byteValue[1] = *(endstr + 1);
        byteValue[2] = '\0'; 

        long long value = strtol(byteValue, NULL, 16); // convert to an integer base 16//

        if (byteCount >= size) // if more bytes are decoded than the actual memory//
        {
            break;
        }

        inst[byteCount++] = value;

        endstr += 2; // pointer moves two places everytime // 
    }

    return byteCount;
}
