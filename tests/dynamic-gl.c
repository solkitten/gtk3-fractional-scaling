#include <gtk/gtk.h>
#include <epoxy/gl.h>
#include <stdio.h>
#include <math.h>
/* Deliberate test seam: vary the public query while WSLg stays at 150%.
 * This tests GtkGLArea's allocation guard, NOT native compositor events. */
static double requested=1.5;
double gdk_window_get_render_scale(GdkWindow *w){return requested;}
static GtkWidget *area; static int step=0, seen[3], failures=0;
static int lw=0,lh=0;
static gboolean render(GtkGLArea*a,GdkGLContext*ctx,gpointer data){
 GtkWidget*w=GTK_WIDGET(a); int x=gtk_widget_get_allocated_width(w),y=gtk_widget_get_allocated_height(w);
 GLint type=0,id=0,rx=0,ry=0,old=0;
 glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE,&type);
 glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME,&id);
 if(type==GL_RENDERBUFFER){glGetIntegerv(GL_RENDERBUFFER_BINDING,&old);glBindRenderbuffer(GL_RENDERBUFFER,id);glGetRenderbufferParameteriv(GL_RENDERBUFFER,GL_RENDERBUFFER_WIDTH,&rx);glGetRenderbufferParameteriv(GL_RENDERBUFFER,GL_RENDERBUFFER_HEIGHT,&ry);glBindRenderbuffer(GL_RENDERBUFFER,old);}
 else {glGetIntegerv(GL_TEXTURE_BINDING_2D,&old);glBindTexture(GL_TEXTURE_2D,id);glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_WIDTH,&rx);glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_HEIGHT,&ry);glBindTexture(GL_TEXTURE_2D,old);}
 if(!lw){lw=x;lh=y;}
 int ex=(int)round(x*requested),ey=(int)round(y*requested);
 if(rx!=ex||ry!=ey||lw!=x||lh!=y)failures++;
 if(!seen[step]++)printf("step=%d scale=%.2f logical=%dx%d allocated=%dx%d expected=%dx%d renderer=%s\n",step,requested,x,y,rx,ry,ex,ey,glGetString(GL_RENDERER));fflush(stdout);
 glClearColor(.15,.25,.35,1);glClear(GL_COLOR_BUFFER_BIT);
 return TRUE;
}
static gboolean advance(gpointer p){if(step==2){gtk_main_quit();return G_SOURCE_REMOVE;}step++;requested=step==1?1.75:1.25;gtk_gl_area_queue_render(GTK_GL_AREA(area));return G_SOURCE_CONTINUE;}
int main(int argc,char **argv){
 gtk_init(&argc,&argv);GtkWidget*w=gtk_window_new(GTK_WINDOW_TOPLEVEL);gtk_window_set_title(GTK_WINDOW(w),"GTK GL fractional transition probe");gtk_window_set_default_size(GTK_WINDOW(w),200,120);gtk_window_set_resizable(GTK_WINDOW(w),FALSE);area=gtk_gl_area_new();gtk_gl_area_set_auto_render(GTK_GL_AREA(area),FALSE);gtk_container_add(GTK_CONTAINER(w),area);g_signal_connect(area,"render",G_CALLBACK(render),NULL);gtk_widget_show_all(w);gtk_gl_area_queue_render(GTK_GL_AREA(area));g_timeout_add(700,advance,NULL);gtk_main();printf("seen=%d/%d/%d failures=%d\n",seen[0],seen[1],seen[2],failures);return !seen[0]||!seen[1]||!seen[2]||failures;
}
