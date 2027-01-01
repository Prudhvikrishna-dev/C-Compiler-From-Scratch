// Nested if-else: inner else and outer else
for(int i=0; i<10; i++)
{
    int a=10;

    if(a>5)
    {
        if(a>8)
        {
            a++;
        }
        else
        {
            a--;
        }
    }
    else
    {
        a=a+2;
    }

    a++;
}
