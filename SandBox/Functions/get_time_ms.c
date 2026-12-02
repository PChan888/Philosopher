// we need to get time using gettimeofday in milliseconds
// header for struct and function
// remember ./a.out
# include <sys/time.h>
# include <stdio.h> 

// we have it at void because we don't need to input anything we are just extracting the 
// time from the Timeval and using gettimeofday to extract it.
// composed of 3 parts /struct/gettimeofday/return/
//
// gettimeofday pulls the time by seconds and fractions of it(mirco) 1 millinionth of a second.
// we need to convert the sec to milli by * 1000 and to convert the millionth(micro) to mill by / 1000.
// awsr: 1792937182.184450

long get_time_ms(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

int main (void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    printf("%ld.%ld\n", (long)tv.tv_sec, (long)tv.tv_usec);   
    printf("%ld\n", get_time_ms());
}