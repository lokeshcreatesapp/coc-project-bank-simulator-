#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Queue node representing a bank customer
typedef struct Customer {
    int arrival_time;
    struct Customer *next;
} Customer;

// Utility for Poisson arrivals per minute
int poisson(double lambda) {
    double L = exp(-lambda);
    double p = 1.0;
    int k = 0;
    do {
        k++;
        p *= (double) rand() / RAND_MAX;
    } while (p > L);
    return k - 1;
}

// Queue management: add customer at end
void add_customer(Customer **front, int arrival_time) {
    Customer *new_customer = malloc(sizeof(Customer));
    new_customer->arrival_time = arrival_time;
    new_customer->next = NULL;

    if (*front == NULL) {
        *front = new_customer;
    } else {
        Customer *temp = *front;
        while (temp->next) temp = temp->next;
        temp->next = new_customer;
    }
}

// Queue management: remove customer from front
int remove_customer(Customer **front) {
    if (*front == NULL) return -1;
    Customer *temp = *front;
    int arrival_time = temp->arrival_time;
    *front = temp->next;
    free(temp);
    return arrival_time;
}

// Sorting helper for median
int compare_int(const void *a, const void *b) {
    return ((int)a) - ((int)b);
}

// Mode calculation
int get_mode(int arr[], int n) {
    int max_count = 0, mode_value = arr[0];
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (arr[j] == arr[i]) count++;
        }
        if (count > max_count) {
            max_count = count;
            mode_value = arr[i];
        }
    }
    return mode_value;
}

double get_mean(int arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += arr[i];
    return sum / n;
}

double get_median(int arr[], int n) {
    qsort(arr, n, sizeof(int), compare_int);
    if (n % 2 == 0)
        return (arr[n/2 - 1] + arr[n/2]) / 2.0;
    else
        return arr[n/2];
}

double get_stddev(int arr[], int n, double mean) {
    double sum_sq = 0.0;
    for (int i = 0; i < n; i++) sum_sq += (arr[i] - mean) * (arr[i] - mean);
    return sqrt(sum_sq / n);
}

int main() {
    int SIMULATION_MINUTES = 480;
    double lambda = 0.0;
    int teller_free_at = 0; // minute when teller can start next service
    int curr_minute;
    int *wait_times = NULL; // dynamically growing array
    int wait_count = 0;
    int max_wait = 0;

    Customer *queue = NULL;

    printf("Enter the average number of customers arriving per minute (lambda): ");
    scanf("%lf", &lambda);

    srand(time(NULL));

    for (curr_minute = 0; curr_minute < SIMULATION_MINUTES; curr_minute++) {
        // Simulate arrivals this minute
        int num_arrivals = poisson(lambda);

        for (int i = 0; i < num_arrivals; i++)
            add_customer(&queue, curr_minute);

        // Teller is free and queue is non-empty
        if (curr_minute >= teller_free_at && queue != NULL) {
            int service_duration = (rand() % 2) + 2; // 2 or 3 minutes
            int arrive_time = remove_customer(&queue);
            int wait_time = curr_minute - arrive_time;
            if (wait_time > max_wait) max_wait = wait_time;
            wait_times = realloc(wait_times, sizeof(int) * (wait_count + 1));
            wait_times[wait_count++] = wait_time;
            teller_free_at = curr_minute + service_duration;
        }
    }

    // End-of-day: finish remaining queue customers
    while (queue != NULL) {
        if (curr_minute >= teller_free_at) {
            int service_duration = (rand() % 2) + 2;
            int arrive_time = remove_customer(&queue);
            int wait_time = curr_minute - arrive_time;
            if (wait_time > max_wait) max_wait = wait_time;
            wait_times = realloc(wait_times, sizeof(int) * (wait_count + 1));
            wait_times[wait_count++] = wait_time;
            teller_free_at = curr_minute + service_duration;
        }
        curr_minute++;
    }

    // Data analysis/report
    if (wait_count == 0) {
        printf("No customers arrived today.\n");
    } else {
        double mean = get_mean(wait_times, wait_count);
        double median = get_median(wait_times, wait_count);
        int mode = get_mode(wait_times, wait_count);
        double stddev = get_stddev(wait_times, wait_count, mean);

        printf("\n--- BANK QUEUE REPORT ---\n");
        printf("Total customers served: %d\n", wait_count);
        printf("Mean wait time: %.2f minutes\n", mean);
        printf("Median wait time: %.2f minutes\n", median);
        printf("Mode wait time: %d minutes\n", mode);
        printf("Standard deviation: %.2f\n", stddev);
        printf("Longest individual wait: %d minutes\n", max_wait);
    }

    free(wait_times);
    return 0;
}