#include "fcgi_stdio.h"

int main(void)
{
    while (FCGI_Accept() >= 0)
    {
        printf("Content-Type: text/plain\r\n\r\nHello, World!");
    }
    return 0;
}