#include <unistd.h>
int main(int c,char**v){if(c<2)write(1,"\n",1);while(--c){v++;while(**v){**v+=32*(**v>64&&**v<91);**v-=32*(((*v)[1]==32||(*v)[1]==9||!(*v)[1])&&**v>96&&**v<123);write(1,(*v)++,1);}write(1,"\n",1);}}
