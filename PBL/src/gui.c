#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "log.h"

#define W 1280
#define H 760

typedef enum { VIEW_LOGS, VIEW_THREATS, VIEW_ANALYSIS } View;

static bool button(Rectangle r, const char *text) {
    Vector2 m = GetMousePosition();
    bool hover = CheckCollisionPointRec(m, r);
    DrawRectangleRounded(r, 0.18f, 8, hover ? (Color){35,70,105,255} : (Color){24,48,73,255});
    DrawText(text, (int)r.x + 14, (int)r.y + 12, 17, RAYWHITE);
    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

static int failed_count(const LogEntry logs[], int n) {
    int c=0; for(int i=0;i<n;i++) if(strcmp(logs[i].status,"FAILED")==0) c++; return c;
}

static int flagged_count(const LogEntry logs[], int n, int threshold) {
    char seen[MAX_LOGS][IP_LEN]; int ns=0, flags=0;
    for(int i=0;i<n;i++) {
        int dup=0; for(int s=0;s<ns;s++) if(strcmp(seen[s],logs[i].ip)==0) dup=1;
        if(dup) continue;
        strncpy(seen[ns],logs[i].ip,IP_LEN-1); seen[ns][IP_LEN-1]='\0'; ns++;
        int f=0; for(int j=0;j<n;j++) if(strcmp(logs[i].ip,logs[j].ip)==0 && strcmp(logs[j].status,"FAILED")==0) f++;
        if(f>=threshold) flags++;
    }
    return flags;
}

static void draw_card(int x, const char *title, int value, const char *sub) {
    DrawRectangleRounded((Rectangle){x,92,210,82},0.12f,8,(Color){18,32,47,255});
    DrawText(title,x+14,104,15,(Color){155,177,198,255});
    DrawText(TextFormat("%d",value),x+14,126,28,RAYWHITE);
    DrawText(sub,x+68,136,13,(Color){105,190,170,255});
}

static void draw_logs(const LogEntry logs[], int n, int selected, int scroll) {
    int x=250,y=220;
    DrawText("EVENT LOGS",x,y-34,22,RAYWHITE);
    DrawRectangle(x,y,990,34,(Color){24,48,73,255});
    DrawText("ID",x+12,y+9,14,RAYWHITE); DrawText("TIME",x+78,y+9,14,RAYWHITE);
    DrawText("IP ADDRESS",x+180,y+9,14,RAYWHITE); DrawText("EVENT",x+400,y+9,14,RAYWHITE);
    DrawText("STATUS",x+620,y+9,14,RAYWHITE);
    int available=n-scroll; if(available<0)available=0; int rows = available < 15 ? available : 15;
    for(int r=0;r<rows;r++) { int i=scroll+r;
        int yy=y+34+r*30;
        Color bg = (i==selected)?(Color){42,66,88,255}:((i%2)?(Color){15,27,39,255}:(Color){12,23,34,255});
        DrawRectangle(x,yy,990,30,bg);
        DrawText(TextFormat("%d",logs[i].id),x+12,yy+8,14,RAYWHITE);
        DrawText(logs[i].timestamp,x+78,yy+8,14,(Color){200,210,220,255});
        DrawText(logs[i].ip,x+180,yy+8,14,(Color){200,210,220,255});
        DrawText(logs[i].event,x+400,yy+8,14,(Color){200,210,220,255});
        Color sc = strcmp(logs[i].status,"FAILED")==0 || strcmp(logs[i].status,"DENIED")==0 ? (Color){245,115,115,255} : (Color){100,210,160,255};
        DrawText(logs[i].status,x+620,yy+8,14,sc);
    }
    if(n>15) DrawText(TextFormat("Showing %d-%d of %d | Mouse wheel to scroll",scroll+1,scroll+rows,n),x,y+34+rows*30+10,14,(Color){145,165,185,255});
}

static void draw_threats(const LogEntry logs[], int n) {
    int x=270,y=225; DrawText("THREAT DETECTION RESULTS",x,y-35,22,RAYWHITE);
    char seen[MAX_LOGS][IP_LEN]; int ns=0,row=0;
    for(int i=0;i<n;i++) {
        int dup=0; for(int s=0;s<ns;s++) if(strcmp(seen[s],logs[i].ip)==0) dup=1;
        if(dup) continue;
        strncpy(seen[ns],logs[i].ip,IP_LEN-1); seen[ns][IP_LEN-1]='\0'; ns++;
        int f=0; for(int j=0;j<n;j++) if(strcmp(logs[i].ip,logs[j].ip)==0 && strcmp(logs[j].status,"FAILED")==0) f++;
        if(f>=3) {
            Rectangle r={x,y+row*82,850,65}; DrawRectangleRounded(r,.12f,8,(Color){50,29,35,255});
            DrawText("SUSPICIOUS IP",x+18,(int)r.y+10,14,(Color){245,120,120,255});
            DrawText(logs[i].ip,x+18,(int)r.y+31,20,RAYWHITE);
            DrawText(TextFormat("%d failed attempts",f),x+270,(int)r.y+31,17,(Color){245,190,100,255});
            DrawText(f>=5?"HIGH RISK":"MEDIUM RISK",x+600,(int)r.y+31,17,(Color){245,120,120,255}); row++;
        }
    }
    DrawText("Heuristic alert: repeated failures indicate suspicious activity, not proof of an attack.",x,y+row*82+18,15,(Color){160,180,200,255});
}

static void draw_analysis(int linearChecks, int binaryChecks, const char *msg) {
    int x=270,y=225; DrawText("DAA ALGORITHM ANALYSIS",x,y-35,22,RAYWHITE);
    const char *rows[][3]={{"Merge Sort","Sort logs","O(n log n)"},{"Quick Sort","Alternative sort","O(n log n) avg; O(n^2) worst"},{"Linear Search","Find event ID","O(n)"},{"Binary Search","Find sorted event ID","O(log n)"},{"KMP","Pattern matching","O(n + m)"},{"Dijkstra","Network shortest path","O(V^2) in this implementation"}};
    DrawRectangle(x,y,880,35,(Color){24,48,73,255}); DrawText("ALGORITHM",x+15,y+10,14,RAYWHITE); DrawText("ROLE",x+245,y+10,14,RAYWHITE); DrawText("COMPLEXITY",x+510,y+10,14,RAYWHITE);
    for(int i=0;i<6;i++){int yy=y+35+i*42;DrawRectangle(x,yy,880,42,(i%2)?(Color){15,27,39,255}:(Color){12,23,34,255});DrawText(rows[i][0],x+15,yy+13,15,RAYWHITE);DrawText(rows[i][1],x+245,yy+13,15,(Color){190,205,218,255});DrawText(rows[i][2],x+510,yy+13,15,(Color){100,210,160,255});}
    DrawText("Last search comparison",x,y+315,18,RAYWHITE);
    DrawText(TextFormat("Linear checks: %d    Binary checks: %d",linearChecks,binaryChecks),x,y+344,17,(Color){245,190,100,255});
    DrawText(msg,x,y+380,16,(Color){170,190,210,255});
}

static int load_dataset(const char *relative, LogEntry logs[]) {
    int n = load_logs(relative, logs, MAX_LOGS);
    if (n >= 0) return n;
#ifdef __APPLE__
    const char *base = GetApplicationDirectory();
    char full[1024];
    snprintf(full, sizeof full, "%s%s", base, relative);
    n = load_logs(full, logs, MAX_LOGS);
#endif
    return n;
}

int main(void) {
    LogEntry logs[MAX_LOGS]; int count=load_dataset("data/sample_logs.csv",logs);
    if(count<0) count=0;
    View view=VIEW_LOGS; int selected=-1,linearChecks=0,binaryChecks=0; char search[16]="115"; int searchLen=3; bool searchActive=false; int scroll=0;
    char status[160]="Loaded data/sample_logs.csv";
    InitWindow(W,H,"CyberShield - C Dashboard"); SetTargetFPS(60);
    while(!WindowShouldClose()) {
        Rectangle searchBox={18, 474, 188, 40};
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) searchActive=CheckCollisionPointRec(GetMousePosition(),searchBox);
        if(searchActive && IsKeyPressed(KEY_BACKSPACE) && searchLen>0){search[--searchLen]='\0';}
        if(searchActive){int key=GetCharPressed(); while(key>0){if(key>='0'&&key<='9'&&searchLen<15){search[searchLen++]=(char)key;search[searchLen]='\0';}key=GetCharPressed();}}
        float wheel=GetMouseWheelMove(); if(view==VIEW_LOGS && wheel!=0){scroll -= (int)wheel; if(scroll<0)scroll=0; int maxScroll=count>15?count-15:0; if(scroll>maxScroll)scroll=maxScroll;}
        BeginDrawing(); ClearBackground((Color){8,17,26,255});
        DrawRectangle(0,0,W,70,(Color){11,25,38,255}); DrawText("CYBERSHIELD",28,18,28,RAYWHITE); DrawText("Cybersecurity Log Threat Detection Dashboard | C17 + raylib",225,26,16,(Color){145,170,190,255});
        DrawRectangle(0,70,225,H-70,(Color){10,22,33,255});
        int by=105;
        if(button((Rectangle){18,by,188,45},"Load Sample Logs")){count=load_dataset("data/sample_logs.csv",logs); if(count<0)count=0; scroll=0; view=VIEW_LOGS;snprintf(status,sizeof status,count?"Loaded %d sample logs":"ERROR: sample_logs.csv not found",count);}
        by+=55;if(button((Rectangle){18,by,188,45},"Load Unsorted Logs")){count=load_dataset("tests/unsorted_logs.csv",logs); if(count<0)count=0; scroll=0; view=VIEW_LOGS;snprintf(status,sizeof status,count?"Loaded %d unsorted logs":"ERROR: unsorted_logs.csv not found",count);}
        by+=55;if(button((Rectangle){18,by,188,45},"Merge Sort")){if(count>0)merge_sort_logs(logs,0,count-1);view=VIEW_LOGS;snprintf(status,sizeof status,"Merge Sort complete - O(n log n)");}
        by+=55;if(button((Rectangle){18,by,188,45},"Quick Sort")){if(count>0)quick_sort_logs(logs,0,count-1);view=VIEW_LOGS;snprintf(status,sizeof status,"Quick Sort complete - average O(n log n)");}
        by+=55;if(button((Rectangle){18,by,188,45},"Detect Threats")){view=VIEW_THREATS;snprintf(status,sizeof status,"Threat scan complete - threshold 3 failed attempts");}
        by+=55;if(button((Rectangle){18,by,188,45},"Algorithm Analysis")){view=VIEW_ANALYSIS;}
        by+=70;DrawText("SEARCH EVENT ID",22,by,14,(Color){145,170,190,255});
        DrawRectangleRounded((Rectangle){18,by+24,188,40},.12f,8,searchActive?(Color){32,57,78,255}:(Color){18,32,47,255});DrawText(searchLen?search:"Enter ID",30,by+35,18,searchLen?RAYWHITE:(Color){120,145,165,255});
        if(button((Rectangle){18,by+72,188,42},"Compare Search")){
            int id=atoi(search); LogEntry sorted[MAX_LOGS]; memcpy(sorted,logs,(size_t)count*sizeof(LogEntry)); if(count>0)merge_sort_logs(sorted,0,count-1);
            int li=linear_search_id(logs,count,id,&linearChecks); int bi=binary_search_id(sorted,count,id,&binaryChecks); selected=li; view=VIEW_ANALYSIS;
            snprintf(status,sizeof status,"ID %d: Linear %s (%d checks), Binary %s (%d checks)",id,li>=0?"FOUND":"NOT FOUND",linearChecks,bi>=0?"FOUND":"NOT FOUND",binaryChecks);
        }
        draw_card(250,"TOTAL LOGS",count,"records"); draw_card(475,"FAILED EVENTS",failed_count(logs,count),"events"); draw_card(700,"FLAGGED IPS",flagged_count(logs,count,3),"threshold >= 3"); draw_card(925,"MAX CAPACITY",MAX_LOGS,"logs");
        if(view==VIEW_LOGS) draw_logs(logs,count,selected,scroll); else if(view==VIEW_THREATS) draw_threats(logs,count); else draw_analysis(linearChecks,binaryChecks,status);
        DrawRectangle(225,H-42,W-225,42,(Color){11,25,38,255}); DrawText(TextFormat("STATUS: %s",status),245,H-28,15,(Color){160,185,205,255});
        EndDrawing();
    }
    CloseWindow(); return 0;
}
