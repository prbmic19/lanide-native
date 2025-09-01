#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OP_LDI  0x1
#define OP_ADD  0x2
#define OP_SET  0x3
#define OP_HLT  0xf

#define ERR_MALFORMED 0x7f // Wrong file!

#define MEM_SIZE 0x100
#define MAGIC_BYTES_SIZE 6
unsigned char magic_bytes[MAGIC_BYTES_SIZE] = {0x03, 0x00, 0x52, 0x4e, 0x41, 0x54}; // \x03\x00RNAT

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: rnat <program.lx>\n");
        return 1;
    }

    FILE *fin = fopen(argv[1], "rb");
    if (!fin)
    {
        perror("fopen");
        return 1;
    }

    char header[6];
    size_t read = fread(header, 1, 6, fin);
    if (read < MAGIC_BYTES_SIZE)
    {
        fprintf(stderr, "Missing magic bytes.\n");
        return ERR_MALFORMED;
    }
    if (memcmp(header, magic_bytes, MAGIC_BYTES_SIZE) != 0)
    {
        fprintf(stderr, "Invalid magic bytes.\n");
        return ERR_MALFORMED;
    }

    unsigned short program[MEM_SIZE];
    size_t count = fread(program, sizeof(unsigned short), MEM_SIZE, fin);
    fclose(fin);

    unsigned char memory[MEM_SIZE] = {0};
    unsigned short registers[4] = {0};
    size_t pc = 0;

    while (pc < count)
    {
        unsigned short instruction = program[pc];
        unsigned char opcode = (instruction >> 12) & 0xf;
        unsigned char r1 = (instruction >> 8) & 0xf;
        unsigned char r2 = (instruction >> 4) & 0xf;
        unsigned char imm = instruction & 0xff;

        switch (opcode)
        {
            case OP_LDI:
                registers[r1] = imm;
                pc++;
                break;
            case OP_ADD:
                registers[r1] += registers[r2];
                pc++;
                break;
            case OP_SET:
                memory[imm] = registers[r1] & 0xff;
                pc++;
                break;
            case OP_HLT:
                goto end;
            default:
                fprintf(stderr, "Illegal instruction at 0x%zx.\n", pc);
                goto end;
        }
    }

end:
    printf("Registers:\n");
    for (int i = 0; i < 4; i++)
    {
        printf("r%d\t0x%x\t%u\n", i, registers[i], registers[i]);
    }

    printf("\nMemory (nonzero values):\n");
    for (int i = 0; i < MEM_SIZE; i++)
    {
        if (memory[i] != 0)
        {
            printf("[0x%02x]\t0x%x\t%u\n", i, memory[i], memory[i]);
        }
    }

    return 0;
}