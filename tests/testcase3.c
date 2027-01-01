// Nested if and while inside a for-loop
for(int i=0; i<10; i++)
{
    int a=10;
    a++;

    if(a>5)
    {
        a=a+2;
        a--;
    }

    while(a<20)
    {
        a++;
    }
}
