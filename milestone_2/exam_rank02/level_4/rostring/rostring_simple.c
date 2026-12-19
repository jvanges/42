#include <unistd.h>

void rostring(char *str)
{
int i = 0;
int start;
int end;
int mot_solo = 1;

while (str[i] == ' ' || str[i] == '\t')
i++;
start = i;
while (str[i] && str[i] != ' ' && str[i] != '\t')
i++;
end = i;
while (str[i] == ' ' || str[i] == '\t')
i++;
if (str[i])
mot_solo = 0;
while (str[i])
{
while (str[i] && str[i] != ' ' && str[i] != '\t')
write(1, &str[i++], 1);
while (str[i] == ' ' || str[i] == '\t')
i++;
if (str[i])
write(1, " ", 1);
}
if (!mot_solo)
write(1, " ", 1);
write(1, str + start, end - start);
}

int main(int argc, char **argv)
{
if (argc >= 2)
rostring(argv[1]);
write(1, "\n", 1);
return 0;
}
