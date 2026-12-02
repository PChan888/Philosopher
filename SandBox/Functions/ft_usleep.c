// ft_usleep is used to (wait) for (eat sleep and think)
// we input long ms based on how long those actions require
// we also input data cause it need it to confirm has_stopped flag
// ie: if simulation has stopped

// normally usleeps just sleeps for set time then wakes up.
// ie: usleep(200000) that is 200 milliseconds in micro seconds 
// however if simu stops it wouldn't know in the long sleep cycle.

// so we need to check intermittently at about 0.2 milliseconds.
// 1/5th of the a 1 ms which is 1/50th times the of the required 10ms variation
// we set a variable that holds the end time of the cycle
// ie: get_time_ms + ms - this can be used to know when the cycle ends in a loop
// for example end = get_time_ms + ms hence the change to ms for all units. 
// we do short interval naps at 0.2 millisecond naps in the loop
// so it's usleep(200) after every check to "has_stopped" in the data which is a flag 
// for if the simulation has_stopped.
// if it has stoped we return; and exit the loop. 

// has_stopped is a funciton created in the monitor file
// context : checks for whether simulation has stopped
// requires mutex to lock the stopped attribute in the data struct then copies the state and 
// unlocks the mutex again before returning what it read

// ft_usleep doesn't return anything so void
// parameters are the sleep time in ms and the data for the flag from data

# include <sys/time.h>
# include <unistd.h>
# include <pthread.h>
# include <unistd.h>

typedef struct s_data
{
    int stopped;
    pthread_mutex_t stop_lock;
} t_data;

//support function
long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
int	has_stopped(t_data *data)
{
	int	stopped;

	pthread_mutex_lock(&data->stop_lock);
	stopped = data->stopped;
	pthread_mutex_unlock(&data->stop_lock);
	return (stopped);
}

// ft_usleep
void ft_usleep(long ms, t_data *data)
{
    long    end;
    
    end = (get_time_ms() + ms); 
    while (get_time_ms() < end)
    {
        if (has_stopped(data))
            return ;
        usleep(200);
    }
}
int main (void)
{
    t_data data;

    data.stopped = 0;
    pthread_mutex_init(&data.stop_lock, NULL);

    

}