#include <stdio.h>
#include <string.h>

#define MAX_JOBS 100
#define WORK_START 11
#define WORK_END 18
#define WORK_HOURS (WORK_END - WORK_START)  // 7 hours

// ===== Structures =====
typedef struct {
    int empID;
    char name[50];
    char post[30];
    char work[50];
    int arrivalTime;
    int burstTime;
    int priority;
} Job;

typedef struct {
    int empID;
    char status[30];
} JobStatus;

// ===== Queue =====
typedef struct {
    int items[MAX_JOBS];
    int front;
    int rear;
} Queue;

Queue jobQueue = {.front = 0, .rear = -1};
Job jobs[MAX_JOBS];
JobStatus jobMap[MAX_JOBS];
int jobCount = 0;

// ===== Helper =====
void removeNewline(char str[]) {
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '\n') { str[i] = '\0'; break; }
}

// ===== Queue Functions =====
void enqueue(int empID) {
    if (jobQueue.rear < MAX_JOBS - 1) {
        jobQueue.items[++jobQueue.rear] = empID;
    } else printf("Queue full!\n");
}

int dequeue() {
    if (jobQueue.front > jobQueue.rear) return -1;
    return jobQueue.items[jobQueue.front++];
}

// ===== Add Job =====
void addJob() {
    if (jobCount >= MAX_JOBS) {
        printf("Job list full!\n");
        return;
    }

    Job newJob;
    printf("Enter Employee ID: ");
    scanf("%d", &newJob.empID);
    getchar();

    for (int i = 0; i < jobCount; i++)
        if (jobs[i].empID == newJob.empID) {
            printf("ID already exists!\n");
            return;
        }

    printf("Enter Name: ");
    fgets(newJob.name, 50, stdin);
    removeNewline(newJob.name);

    printf("Enter Post: ");
    fgets(newJob.post, 30, stdin);
    removeNewline(newJob.post);

    printf("Enter Work: ");
    fgets(newJob.work, 50, stdin);
    removeNewline(newJob.work);

    printf("Enter Arrival Time (e.g., 11 for 11 AM): ");
    scanf("%d", &newJob.arrivalTime);

    printf("Enter Work Duration (hours): ");
    scanf("%d", &newJob.burstTime);

    printf("Enter Priority (higher = more important): ");
    scanf("%d", &newJob.priority);

    jobs[jobCount] = newJob;
    jobMap[jobCount].empID = newJob.empID;

    // ✅ Automatically set initial status
    if (newJob.burstTime >= WORK_HOURS)
        strcpy(jobMap[jobCount].status, "Completed");
    else
        strcpy(jobMap[jobCount].status, "Pending");

    enqueue(newJob.empID);
    jobCount++;

    printf("\nJob added successfully!\n");
    printf("----------------------------------------------\n");
    printf("Employee ID : %d\n", newJob.empID);
    printf("Name         : %s\n", newJob.name);
    printf("Post         : %s\n", newJob.post);
    printf("Work         : %s\n", newJob.work);
    printf("Arrival Time : %d:00\n", newJob.arrivalTime);
    printf("Work Hours   : %d hour(s)\n", newJob.burstTime);
    printf("Priority     : %d\n", newJob.priority);
    printf("Status       : %s\n", jobMap[jobCount - 1].status);
    printf("----------------------------------------------\n");
}

// ===== Find Job Index =====
int findJobIndex(int empID) {
    for (int i = 0; i < jobCount; i++)
        if (jobs[i].empID == empID)
            return i;
    return -1;
}

// ===== Sort by Priority then ID =====
void sortJobs() {
    for (int i = 0; i < jobCount - 1; i++) {
        for (int j = i + 1; j < jobCount; j++) {
            if (jobs[i].priority < jobs[j].priority ||
                (jobs[i].priority == jobs[j].priority && jobs[i].empID > jobs[j].empID)) {
                Job temp = jobs[i];
                jobs[i] = jobs[j];
                jobs[j] = temp;
            }
        }
    }
}

// ===== Dispatch Jobs =====
void dispatchJobs() {
    if (jobQueue.front > jobQueue.rear) {
        printf("No jobs to dispatch!\n");
        return;
    }

    sortJobs();
    jobQueue.front = 0;
    jobQueue.rear = -1;
    for (int i = 0; i < jobCount; i++) enqueue(jobs[i].empID);

    int currentTime = WORK_START;
    int day = 1;

    printf("\n===== Dispatching Jobs =====\n");
    printf("Working Hours: 11 AM to 6 PM (7 hours per day)\n");

    while (jobQueue.front <= jobQueue.rear) {
        int empID = dequeue();
        int idx = findJobIndex(empID);
        if (idx == -1) continue;

        Job *j = &jobs[idx];

        if (j->arrivalTime > currentTime)
            currentTime = j->arrivalTime;

        printf("\n[Day %d]\n", day);
        printf("Employee %d (%s)\n", j->empID, j->name);
        printf("Post: %s | Work: %s\n", j->post, j->work);
        printf("Priority: %d | Arrival: %d:00\n", j->priority, j->arrivalTime);

        int availableToday = WORK_END - currentTime;

        if (j->burstTime <= availableToday) {
            printf("Worked from %d:00 to %d:00 (%d hours)\n",
                   currentTime, currentTime + j->burstTime, j->burstTime);

            strcpy(jobMap[idx].status, "Completed");
            currentTime += j->burstTime;
        } else {
            printf("Worked from %d:00 to %d:00 (%d hours)\n",
                   currentTime, WORK_END, availableToday);

            j->burstTime -= availableToday;
            strcpy(jobMap[idx].status, "Pending (Carry Over)");
            enqueue(j->empID);
            printf("Status: Pending (Carry Over), %d hour(s) left\n", j->burstTime);

            currentTime = WORK_START;
            day++;
        }

        if (currentTime >= WORK_END) {
            currentTime = WORK_START;
            day++;
        }
    }

    printf("\nAll jobs completed up to Day %d.\n", day);
}

// ===== View Status =====
void viewStatus() {
    if (jobCount == 0) {
        printf("No jobs!\n");
        return;
    }

    printf("\nEmpID\tName\t\tPost\t\tPriority\tStatus\n");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < jobCount; i++) {
        printf("%d\t%-10s\t%-10s\t%d\t\t%s\n",
               jobs[i].empID,
               jobs[i].name,
               jobs[i].post,
               jobs[i].priority,
               jobMap[i].status);
    }
}

// ===== Delete Job =====
void deleteJob() {
    int id, found = 0;
    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < jobCount; i++) {
        if (jobs[i].empID == id) {
            found = 1;
            for (int j = i; j < jobCount - 1; j++) {
                jobs[j] = jobs[j + 1];
                jobMap[j] = jobMap[j + 1];
            }
            jobCount--;
            printf("Job deleted!\n");
            break;
        }
    }

    if (!found)
        printf("Job not found!\n");
}

// ===== Main Menu =====
int main() {
    int choice;
    do {
        printf("\n===== Employee Job Scheduler =====\n");
        printf("Working Hours: 11 AM to 6 PM (7 hours)\n");
        printf("1. Add Job\n2. Delete Job\n3. Dispatch Jobs\n4. View Status\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addJob(); break;
            case 2: deleteJob(); break;
            case 3: dispatchJobs(); break;
            case 4: viewStatus(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
