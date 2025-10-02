double test_sink(int x, double y)
{
    return 0;
}

void test_while_2(int i)
{
    while(i)
    {
        while(i)
        {
            i--;
        }
    }
}

void test_for_2(int i, double k)
{
    int j;
    int kk;

    for (j = 0; j < 10; j++)
        for (kk=0; kk < 4; kk++)
            k += 1;
}

int test_do(int a, int b, int c)
{
    do
    {
        b++;

    } while(a);
}

void test_time(int a)
{
    int i;

    if (a < 0) return;

    for (i = 0; i < 2; i++)
    {
        int j = i;
        int k = 3;
        while (k--)
        {
            int j = 10;
            while (j--)
            {
            }

            sleep(.3);
            test_time(--a);
        }
        sleep(.2);
    }
}

int main()
{
    int i = 0;

    // test_while_2(10);
    // test_for_2(8, 2.0);
    // test_do(0, 1, 2);


    test_time(2);


    return 0;
}

