#include<stdio.h>
int main(){
    int partitions,processes;
    int part_size[50],proc_size[50];
    int i,j;
    int allocated[20]={0};
    int internal_frag=0;

    printf("Enter the number of partitions: \n");
    scanf("%d",&partitions);
    printf("Enter size of each partition: \n");
    for(int i=0;i<partitions;i++){
        scanf("%d",&part_size[i]);
    }
    printf("Enter number of processes: \n");
        scanf("%d",&processes);
     printf("Enter size of each process: \n");

    for(int i=0;i<processes;i++){
        scanf("%d",&proc_size[i]);
    }
//Allocation

for(i=0;i<processes;i++){
    for(j=0;j<partitions;j++){
        if(!allocated[j] && part_size[j]>=proc_size[i]){
            allocated[j]=1;
            int frag = part_size[j]-proc_size[i];
            internal_frag+=frag;
            printf("Process %d allocated to partition %d | Internal Fragmentation: %d\n",i+1,j+1,frag);
            break;
        }
    }
    if(j==partitions){
        printf("Process %d cannot be allocated\n",i+1);
    }
}

printf("Total internal fragmentation: %d",internal_frag);
}