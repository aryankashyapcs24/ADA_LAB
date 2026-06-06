#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool canFinish(int numCourses, int **prerequisites,
               int prerequisitesSize,
               int *prerequisitesColSize)
{
    int *indegree = (int *)calloc(numCourses, sizeof(int));

    for (int i = 0; i < prerequisitesSize; i++)
    {
        int a = prerequisites[i][0];
        indegree[a]++;
    }

    int *queue = (int *)malloc(numCourses * sizeof(int));
    int front = 0, rear = 0;

    for (int i = 0; i < numCourses; i++)
    {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    int finished = 0;

    while (front < rear)
    {
        int course = queue[front++];
        finished++;

        for (int i = 0; i < prerequisitesSize; i++)
        {
            if (prerequisites[i][1] == course)
            {
                int next = prerequisites[i][0];
                indegree[next]--;

                if (indegree[next] == 0)
                    queue[rear++] = next;
            }
        }
    }

    free(indegree);
    free(queue);

    return finished == numCourses;
}