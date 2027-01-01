// Invalid expression inside a nested if block
for(int i=0; i<10; i++)
{
    int a=10;

    if(a>5)
    {
        a++;
        a+;
    }
}
