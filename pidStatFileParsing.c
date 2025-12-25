#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void pidStatFileParse(int pid){
    char path[64];//the path, that is :/proc/pid/stat file
    // char tempPath[64]=("/proc/%d/stat",pid);
    snprintf(path,sizeof(path),"/proc/%d/stat",pid);
    FILE* fptr=fopen(path,"r");
    if(!fptr){
        fprintf(stderr,"cant read file for given pid");
        exit(EXIT_FAILURE);
    }
    char* buffer=(char *) malloc(1024);
    if(!buffer){
        fprintf(stderr,"memory allocation failed");
        // free(buffer);
        fclose(fptr);
        return;
    }
    //the /proc/pid/stat file is a single line file so one fgets is enough
    if(!fgets(buffer,1024,fptr)){
        fprintf(stderr,"stat file corrupted for pid %d",pid);
        free(buffer);
        fclose(fptr);
        exit(EXIT_FAILURE);
    }
    // buffer now contains all the data in the stat file line.
    //will now extract the command name for the pid
    //1 (systemd) S 0 1 1 0 -1 4194560 30511 328972 108 2158 62 133 517 372 20 0 1 0 7 23871488 3541 18446744073709551615 1 1 0 0 0 0 671173123 4096 1260 0 0 0 17 6 0 0 0 0 0 0 0 0 0 0 0 0 0
    //need to extract pointers to first ( and last ) for the file name
    char* open=strchr(buffer,'(');//strchr returns ponter to first occurence of (
    char* close=strrchr(buffer,')');//strrchr returns pointer to last occurence of )
    if(!open||!close||close<open){
        fprintf(stderr,"malformed file");
        fclose(fptr);
        free(buffer);
        exit(EXIT_FAILURE);
    }
    int size=close-open-1; //length of the commandname
    char commandName[256];
    int commandNameSize;//we will put the contents from open +1 upto close-1 if that length is less than 256, 
    //otherwise if the name of the command is more than 256 chars long, we use only 256 chars
    if(size>=256){
        //also checking for equality because we will have to append the terminating char \0 at the end
        commandNameSize=255;

    }
    else{
        commandNameSize=size;
    }
    strncpy(commandName,open+1,commandNameSize);
    commandName[commandNameSize]='\0';

    // we now have the command name with us, need the state and the numbered parameters


    char state;
    char* statePos=close+2;//the state comes after a space after the closing bracket of command name and is single-character long
    state=*(statePos);




    int ppid, pgrp, session, tty_nr, tpgid;
    unsigned int flags;
    unsigned long minflt, cminflt, majflt, cmajflt;
    unsigned long utime, stime;
    long cutime, cstime, priority, nice, numThreads, itrealvalue;
    unsigned long long starttime;
    unsigned long vsize;
    long rss;
    // we start from the substring after the state is found and use sscanf to find these parameters
    int found=sscanf(close+4,"%d %d %d %d %d %u %lu %lu %lu %lu %lu %lu %ld %ld %ld %ld %ld %ld %lld %lu %ld",
            &ppid, &pgrp, &session, &tty_nr, &tpgid, &flags, &minflt, &cminflt,
             &majflt, &cmajflt, &utime, &stime, &cutime, &cstime, &priority,
             &nice, &numThreads, &itrealvalue, &starttime, &vsize, &rss);
    if(found<21){
        fprintf(stderr,"could not parse file properly");
        free(buffer);
        fclose(fptr);
        exit(EXIT_FAILURE);
    }
    printf("pid of process %d:\n", pid);
    printf("CommandName :%s\n", commandName);
    printf("state :%c\n", state);
    printf("Utime:%lu\n", utime);
    printf("Stime:%lu\n", stime);
    printf("ppid:%d\n", ppid);
    printf("Priority:%ld\n", priority);
    printf("Nice:%ld\n", nice);
    printf("NumThreads: %ld\n", numThreads);
    printf("Starttime: %llu\n", starttime);
    printf("VSize: %lu\n", vsize);
    printf("RSS: %ld\n", rss);

    free(buffer);
    fclose(fptr);


}

int main(){
    int pid;
    printf("enter pid");
    if (scanf("%d", &pid) != 1) {
        fprintf(stderr, "Invalid input\n");
        return EXIT_FAILURE;
    }
    if(pid<=0){
        printf("the first pid is pid 1");
        return EXIT_FAILURE;
    }
    pidStatFileParse(pid);
    return EXIT_SUCCESS;
}
