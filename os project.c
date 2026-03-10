#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>


int total_students; 
int total_glasses;  
int glasses_in_use = 0; 

sem_t glasses_sem; 

void* student_thread(void* arg) {
    int student_id = *((int*)arg);

   
    if (sem_wait(&glasses_sem) != 0) {
        perror("sem_wait");
        pthread_exit(NULL);
    }

   
    glasses_in_use++;
    printf("Student %d got a pair of 3D glasses and is watching the movie. Glasses in use: %d\n", student_id, glasses_in_use);

   
    sleep(1); 

   
    glasses_in_use--;
    printf("Student %d has finished watching the movie and returned 3D glasses. Glasses in use: %d\n", student_id, glasses_in_use);
    sem_post(&glasses_sem);

    
    pthread_exit(NULL);
}

int main() {
   
    printf("Enter the number of students: ");
    scanf("%d", &total_students);

    printf("Enter the number of 3D glasses: ");
    scanf("%d", &total_glasses);

    
    if (total_students <= 0 || total_glasses <= 0) {
        fprintf(stderr, "Invalid input. Please provide positive integers for the number of students and 3D glasses.\n");
        exit(EXIT_FAILURE);
    }

    
    sem_init(&glasses_sem, 0, total_glasses);

    
    pthread_t students[total_students];
    int student_ids[total_students];

    for (int i = 0; i < total_students; i++) {
        student_ids[i] = i + 1;
        printf("Creating thread for Student %d\n", student_ids[i]);
        pthread_create(&students[i], NULL, student_thread, &student_ids[i]);
    }

    
    for (int i = 0; i < total_students; i++) {
        printf("Waiting for thread of Student %d to finish\n", student_ids[i]);
        pthread_join(students[i], NULL);
        
    }

    
    sem_destroy(&glasses_sem);

    printf("All students have finished their activities.\n");
    return 0;
}
