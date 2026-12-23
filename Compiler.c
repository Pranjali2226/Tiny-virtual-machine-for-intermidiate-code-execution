
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INSTRUCTIONS 100
#define MAX_REGISTERS 10

typedef struct {
    char opcode[20];
    int operand1;
    int operand2;
    int operand3;
} Instruction;

Instruction program[MAX_INSTRUCTIONS];

int registers[MAX_REGISTERS] = {0};
int instructionCount = 0;
int PC = 0;

/* Display register values */
void displayRegisters() {
    printf("\n========== REGISTER STATUS ==========\n");

    for (int i = 0; i < MAX_REGISTERS; i++) {
        printf("R%d = %d\n", i, registers[i]);
    }

    printf("=====================================\n");
}

/* Validate register number */
int validRegister(int r) {
    return r >= 0 && r < MAX_REGISTERS;
}

/* Execute intermediate instructions */
void executeProgram() {

    printf("\n========== EXECUTION STARTED ==========\n\n");

    while (PC < instructionCount) {

        Instruction inst = program[PC];

        printf("PC %02d: %s\n", PC, inst.opcode);

        if (strcmp(inst.opcode, "LOAD") == 0) {

            if (!validRegister(inst.operand1))
                goto invalidRegister;

            registers[inst.operand1] = inst.operand2;
        }

        else if (strcmp(inst.opcode, "MOV") == 0) {

            if (!validRegister(inst.operand1) ||
                !validRegister(inst.operand2))
                goto invalidRegister;

            registers[inst.operand1] =
                registers[inst.operand2];
        }

        else if (strcmp(inst.opcode, "ADD") == 0 ||
                 strcmp(inst.opcode, "SUB") == 0 ||
                 strcmp(inst.opcode, "MUL") == 0 ||
                 strcmp(inst.opcode, "DIV") == 0) {

            if (!validRegister(inst.operand1) ||
                !validRegister(inst.operand2) ||
                !validRegister(inst.operand3))
                goto invalidRegister;

            int a = registers[inst.operand2];
            int b = registers[inst.operand3];

            if (strcmp(inst.opcode, "ADD") == 0)
                registers[inst.operand1] = a + b;

            else if (strcmp(inst.opcode, "SUB") == 0)
                registers[inst.operand1] = a - b;

            else if (strcmp(inst.opcode, "MUL") == 0)
                registers[inst.operand1] = a * b;

            else if (strcmp(inst.opcode, "DIV") == 0) {

                if (b == 0) {
                    printf("Error: Division by zero!\n");
                    return;
                }

                registers[inst.operand1] = a / b;
            }
        }

        else if (strcmp(inst.opcode, "PRINT") == 0) {

            if (!validRegister(inst.operand1))
                goto invalidRegister;

            printf("OUTPUT: R%d = %d\n",
                   inst.operand1,
                   registers[inst.operand1]);
        }

        else if (strcmp(inst.opcode, "JMP") == 0) {

            if (inst.operand1 < 0 ||
                inst.operand1 >= instructionCount) {
                printf("Error: Invalid jump address!\n");
                return;
            }

            PC = inst.operand1;
            continue;
        }

        else if (strcmp(inst.opcode, "JZ") == 0) {

            if (!validRegister(inst.operand1))
                goto invalidRegister;

            if (registers[inst.operand1] == 0) {

                if (inst.operand2 < 0 ||
                    inst.operand2 >= instructionCount) {
                    printf("Error: Invalid jump address!\n");
                    return;
                }

                PC = inst.operand2;
                continue;
            }
        }

        else if (strcmp(inst.opcode, "HALT") == 0) {

            printf("\nProgram terminated successfully.\n");
            displayRegisters();
            return;
        }

        else {
            printf("Error: Unknown instruction!\n");
            return;
        }

        PC++;
    }

    displayRegisters();
    return;

invalidRegister:
    printf("Error: Invalid register number!\n");
}

/* Main function */
int main() {

    char line[100];

    printf("==========================================\n");
    printf("          TINY VIRTUAL MACHINE\n");
    printf("     INTERMEDIATE CODE EXECUTION\n");
    printf("==========================================\n");

    printf("\nSupported Instructions:\n");
    printf("LOAD  R1 Value\n");
    printf("MOV   R1 R2\n");
    printf("ADD   R1 R2 R3\n");
    printf("SUB   R1 R2 R3\n");
    printf("MUL   R1 R2 R3\n");
    printf("DIV   R1 R2 R3\n");
    printf("PRINT R1\n");
    printf("JMP   Address\n");
    printf("JZ    R1 Address\n");
    printf("HALT\n");

    printf("\nUse register numbers from 0 to 9.\n");
    printf("Example: LOAD 1 10\n");

    printf("\nEnter number of instructions: ");

    if (scanf("%d", &instructionCount) != 1 ||
        instructionCount <= 0 ||
        instructionCount > MAX_INSTRUCTIONS) {

        printf("Invalid instruction count!\n");
        return 1;
    }

    getchar();

    printf("\nEnter intermediate instructions:\n\n");

    for (int i = 0; i < instructionCount; i++) {

        printf("%02d: ", i);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return 1;

        int count = sscanf(line, "%19s %d %d %d",
               program[i].opcode,
               &program[i].operand1,
               &program[i].operand2,
               &program[i].operand3);

        char *op = program[i].opcode;
        int expected = 0;

        if (strcmp(op, "LOAD") == 0 ||
            strcmp(op, "MOV") == 0 ||
            strcmp(op, "JZ") == 0)
            expected = 3;

        else if (strcmp(op, "ADD") == 0 ||
                 strcmp(op, "SUB") == 0 ||
                 strcmp(op, "MUL") == 0 ||
                 strcmp(op, "DIV") == 0)
            expected = 4;

        else if (strcmp(op, "PRINT") == 0 ||
                 strcmp(op, "JMP") == 0)
            expected = 2;

        else if (strcmp(op, "HALT") == 0)
            expected = 1;

        if (expected == 0 || count != expected) {
            printf("Error: Invalid instruction format!\n");
            return 1;
        }
    }

    executeProgram();

    return 0;
}
