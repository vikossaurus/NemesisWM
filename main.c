#define _POSIX_C_SOURCE 200809L
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_ITEMS 32
#define TEXT_LEN 128
#define CMD_LEN 256
#define ROW_H 30
#define MENU_W 220

typedef struct { char name[TEXT_LEN]; char command[CMD_LEN]; } MenuItem;
static Display *dpy;
static Window root, menu = 0;
static GC gc;
static XFontStruct *font;
static MenuItem items[MAX_ITEMS];
static int item_count = 0;
static int menu_h = 0;
static unsigned long bg, fg, accent;
static char terminal_cmd[CMD_LEN] = "xterm";
static char menu_title[TEXT_LEN] = "NEMESIS";

static unsigned long color(const char *s, unsigned long fallback) {
    XColor c, exact;
    if (s && XAllocNamedColor(dpy, DefaultColormap(dpy, DefaultScreen(dpy)), s, &c, &exact))
        return c.pixel;
    return fallback;
}
static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n-1]=='\n' || s[n-1]=='\r' || s[n-1]==' ' || s[n-1]=='\t')) s[--n]=0;
    char *p=s; while (*p==' ' || *p=='\t') p++;
    if (p != s) memmove(s,p,strlen(p)+1);
}
static void unquote(char *s) {
    size_t n=strlen(s);
    if (n>=2 && ((s[0]=='"' && s[n-1]=='"') || (s[0]=='\'' && s[n-1]=='\''))) {
        memmove(s,s+1,n-2); s[n-2]=0;
    }
}
static void load_config(const char *path) {
    FILE *f=fopen(path,"r");
    if (!f) return;
    char line[512]; int current=-1;
    while (fgets(line,sizeof(line),f)) {
        trim(line);
        if (!line[0] || line[0]=='#') continue;
        char *colon=strchr(line,':'); if (!colon) continue;
        *colon=0; char *key=line; char *value=colon+1; trim(key); trim(value); unquote(value);
        if (!strcmp(key,"terminal")) snprintf(terminal_cmd,sizeof(terminal_cmd),"%s",value);
        else if (!strcmp(key,"title")) snprintf(menu_title,sizeof(menu_title),"%s",value);
        else if (!strcmp(key,"background")) bg=color(value,bg);
        else if (!strcmp(key,"foreground")) fg=color(value,fg);
        else if (!strcmp(key,"accent")) accent=color(value,accent);
        else if (!strcmp(key,"- name")) {
            if (item_count < MAX_ITEMS) {
                current=item_count++;
                snprintf(items[current].name,sizeof(items[current].name),"%s",value);
                items[current].command[0]=0;
            }
        } else if (!strcmp(key,"command") && current>=0) {
            snprintf(items[current].command,sizeof(items[current].command),"%s",value);
        }
    }
    fclose(f);
}
static void spawn(const char *cmd) {
    if (!cmd || !*cmd || !strcmp(cmd,"nemesis-quit")) return;
    pid_t pid=fork();
    if (pid==0) {
        setsid();
        execl("/bin/sh","sh","-c",cmd,(char*)NULL);
        _exit(127);
    }
}
static void draw_menu(void) {
    if (!menu) return;
    XSetForeground(dpy,gc,bg);
    XFillRectangle(dpy,menu,gc,0,0,MENU_W,menu_h);
    XSetForeground(dpy,gc,accent);
    XFillRectangle(dpy,menu,gc,0,0,MENU_W,ROW_H);
    XSetForeground(dpy,gc,bg);
    XDrawString(dpy,menu,gc,10,20,menu_title,(int)strlen(menu_title));
    XSetForeground(dpy,gc,fg);
    for (int i=0;i<item_count;i++)
        XDrawString(dpy,menu,gc,12,ROW_H+(i*ROW_H)+20,items[i].name,(int)strlen(items[i].name));
    XFlush(dpy);
}
static void close_menu(void) {
    if (menu) { XDestroyWindow(dpy,menu); menu=0; }
}
static void open_menu(int x, int y) {
    close_menu();
    menu_h=ROW_H*(item_count+1);
    if (menu_h<ROW_H*2) menu_h=ROW_H*2;
    int sw=DisplayWidth(dpy,DefaultScreen(dpy)), sh=DisplayHeight(dpy,DefaultScreen(dpy));
    if (x+MENU_W>sw) x=sw-MENU_W;
    if (y+menu_h>sh) y=sh-menu_h;
    XSetWindowAttributes a; a.override_redirect=True; a.background_pixel=bg;
    menu=XCreateWindow(dpy,root,x,y,MENU_W,menu_h,1,CopyFromParent,InputOutput,CopyFromParent,CWOverrideRedirect|CWBackPixel,&a);
    XSelectInput(dpy,menu,ExposureMask|ButtonPressMask);
    XMapRaised(dpy,menu); draw_menu();
}
static void manage(Window w) {
    XWindowAttributes a;
    if (!XGetWindowAttributes(dpy,w,&a) || a.override_redirect) return;
    XSelectInput(dpy,w,EnterWindowMask|FocusChangeMask|PropertyChangeMask);
    XMapWindow(dpy,w);
}
int main(int argc,char **argv) {
    const char *cfg = argc>1 ? argv[1] : "config/nemesis.yml";
    dpy=XOpenDisplay(NULL);
    if (!dpy) { fprintf(stderr,"NEMESIS: cannot open X display\n"); return 1; }
    int screen=DefaultScreen(dpy); root=RootWindow(dpy,screen);
    bg=BlackPixel(dpy,screen); fg=WhitePixel(dpy,screen); accent=WhitePixel(dpy,screen);
    load_config(cfg);
    font=XLoadQueryFont(dpy,"fixed");
    if (!font) font=XQueryFont(dpy,XGContextFromGC(DefaultGC(dpy,screen)));
    gc=XCreateGC(dpy,root,0,NULL); if(font) XSetFont(dpy,gc,font->fid);
    XSetWindowAttributes wa; wa.event_mask=SubstructureRedirectMask|SubstructureNotifyMask|ButtonPressMask|KeyPressMask;
    XChangeWindowAttributes(dpy,root,CWEventMask,&wa);
    XGrabKey(dpy,XKeysymToKeycode(dpy,XK_Return),Mod1Mask,root,True,GrabModeAsync,GrabModeAsync);
    XGrabKey(dpy,XKeysymToKeycode(dpy,XK_q),Mod1Mask|ShiftMask,root,True,GrabModeAsync,GrabModeAsync);
    XSync(dpy,False);
    for (;;) {
        XEvent e; XNextEvent(dpy,&e);
        if (e.type==MapRequest) manage(e.xmaprequest.window);
        else if (e.type==ConfigureRequest) {
            XConfigureRequestEvent *c=&e.xconfigurerequest;
            XWindowChanges wc={c->x,c->y,c->width,c->height,c->border_width,c->above,c->detail};
            XConfigureWindow(dpy,c->window,c->value_mask,&wc);
        } else if (e.type==ButtonPress && e.xbutton.window==root && e.xbutton.button==Button3) {
            open_menu(e.xbutton.x_root,e.xbutton.y_root);
        } else if (e.type==ButtonPress && menu && e.xbutton.window==menu) {
            int idx=(e.xbutton.y-ROW_H)/ROW_H;
            if (e.xbutton.y>=ROW_H && idx>=0 && idx<item_count) spawn(items[idx].command);
            close_menu();
        } else if (e.type==KeyPress) {
            KeySym k=XLookupKeysym(&e.xkey,0);
            if (k==XK_Return && (e.xkey.state&Mod1Mask)) spawn(terminal_cmd);
            else if (k==XK_q && (e.xkey.state&Mod1Mask) && (e.xkey.state&ShiftMask)) break;
        } else if (e.type==Expose && menu && e.xexpose.window==menu && e.xexpose.count==0) draw_menu();
    }
    close_menu();
    XCloseDisplay(dpy);
    return 0;
}
