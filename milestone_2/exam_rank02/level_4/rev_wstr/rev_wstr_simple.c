#include <unistd.h>

void rev_wstr(char *str)
{
int i = 0;
int start;
int end;

while (str[i])
i++;
while (i > 0 && (str[i - 1] == ' ' || str[i - 1] == '\t'))
i--;
while (i > 0)
{
end = i;
while (i > 0 && str[i - 1] != ' ' && str[i - 1] != '\t')
i--;
start = i;
while (start < end)
write(1, &str[start++], 1);
while (i > 0 && (str[i - 1] == ' ' || str[i - 1] == '\t'))
i--;
if (i > 0)
write(1, " ", 1);
}
}

int main(int argc, char **argv)
{
if (argc == 2)
rev_wstr(argv[1]);
write(1, "\n", 1);
return 0;
}
