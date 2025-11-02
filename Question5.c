#include <stdio.h>

int getLength(char msg[])
{
    int i = 0;
    while(msg[i] != '\0')
        i++;
    return i;
}

void removeNewline(char msg[])
{
    int i = 0;
    while (msg[i] != '\0')
    {
        if(msg[i] == '\n')
        {
            msg[i] = '\0';
            return;
        }
        i++;
    }
}

void encodeMessage(char msg[])
{
    int len = getLength(msg);
    int i, j;

    for(i = 0, j = len - 1; i < j; i++, j--)
    {
        char temp = msg[i];
        msg[i] = msg[j];
        msg[j] = temp;
    }

    for(i = 0; msg[i] != '\0'; i++)
    {
        msg[i] ^= (1 << 1);
        msg[i] ^= (1 << 4);
    }
}

void decodeMessage(char msg[])
{
    int len = getLength(msg);
    int i, j;

    for(i = 0; msg[i] != '\0'; i++)
    {
        msg[i] ^= (1 << 1);
        msg[i] ^= (1 << 4);
    }

    for(i = 0, j = len - 1; i < j; i++, j--)
    {
        char temp = msg[i];
        msg[i] = msg[j];
        msg[j] = temp;
    }
}

int main()
{
    char msg[500];
    int choice;

    while(1)
    {
        printf("\n--- TCS Secure Messaging System ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        if(choice == 1)
        {
            printf("Enter message: ");
            fgets(msg, 500, stdin);
            removeNewline(msg);

            encodeMessage(msg);
            printf("Encoded Message: %s\n", msg);
        }
        else if(choice == 2)
        {
            printf("Enter encoded message: ");
            fgets(msg, 500, stdin);
            removeNewline(msg);

            decodeMessage(msg);
            printf("Decoded Message: %s\n", msg);
        }
        else if(choice == 3)
        {
            printf("Exiting system.\n");
            break;
        }
        else
        {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
