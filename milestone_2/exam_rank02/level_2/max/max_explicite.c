int max(int *tab, unsigned int len)
{
if (len == 0)
return 0;

unsigned int i = 0;
int res = tab[i];

if (len == 1)
return tab[i];

while (i < len)
{
if (tab[i] > res)
res = tab[i];
i++;
}
return res;
}
