#include <stdio.h>

int main()
{
    int n, i, timeQuantum, currentTime = 0;
    int arrival[20], burst[20], remaining[20];
    int completion[20], waiting[20], turnaround[20];
    int added[20] = {0}, queue[10000];
    int front = 0, rear = 0, completed = 0;
    int totalWait = 0, totalTurnaround = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival time and burst time for P%d: ", i + 1);
        scanf("%d %d", &arrival[i], &burst[i]);

        remaining[i] = burst[i];
        completion[i] = waiting[i] = turnaround[i] = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &timeQuantum);

    while (completed < n)
    {
        for (i = 0; i < n; i++)
        {
            if (!added[i] && arrival[i] <= currentTime)
            {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if (front == rear)
        {
            currentTime++;
            continue;
        }

        int p = queue[front++];

        int slice = remaining[p] < timeQuantum ?
                    remaining[p] : timeQuantum;

        currentTime += slice;
        remaining[p] -= slice;

        for (i = 0; i < n; i++)
        {
            if (!added[i] && arrival[i] <= currentTime)
            {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if (remaining[p] > 0)
        {
            queue[rear++] = p;
        }
        else
        {
            completion[p] = currentTime;
            turnaround[p] = completion[p] - arrival[p];
            waiting[p] = turnaround[p] - burst[p];

            totalWait += waiting[p];
            totalTurnaround += turnaround[p];
            completed++;
        }
    }

    printf("\nProcess\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, arrival[i], burst[i], completion[i],
               waiting[i], turnaround[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n",
           (float)totalWait / n);

    printf("Average Turnaround Time = %.2f\n",
           (float)totalTurnaround / n);

    return 0;
}
