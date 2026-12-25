#include <gtk/gtk.h>
#include <epoxy/gl.h>
#include <stdio.h>
#include <math.h>
static GtkWidget *win,*box,*area;
static int phase=0, rendered=0, failures=0, seen[3];
static gboolean draw(GtkWidget *w,cairo_t *cr,gpointer p){
  double sx,sy;cairo_surface_get_device_scale(cairo_get_group_target(cr),&sx,&sy);
  if(!seen[phase]++){printf("PHASE %d scale %.3f surface-type %d\n",phase,sx,cairo_surface_get_type(cairo_get_group_target(cr)));fflush(stdout);}
  if(fabs(sx-1.5)>0.001||fabs(sy-1.5)>0.001) failures++;
  return FALSE;
}
static gboolean render(GtkGLArea *a,GdkGLContext *ctx,gpointer p){
  GLint v[4];glGetIntegerv(GL_VIEWPORT,v);
  int ew=(int)round(gtk_widget_get_allocated_width(GTK_WIDGET(a))*1.5);
  int eh=(int)round(gtk_widget_get_allocated_height(GTK_WIDGET(a))*1.5);
  if(v[2]!=ew||v[3]!=eh)failures++;
  glClearColor(0.1,0.3,0.6,1);glClear(GL_COLOR_BUFFER_BIT);
  if(!rendered++){printf("GL render: %s viewport=%dx%d expected=%dx%d\n",glGetString(GL_RENDERER),v[2],v[3],ew,eh);fflush(stdout);}
  return TRUE;
}
static gboolean add(gpointer p){
  phase=1;area=gtk_gl_area_new();gtk_widget_set_size_request(area,100,100);
  g_signal_connect(area,"render",G_CALLBACK(render),NULL);gtk_box_pack_start(GTK_BOX(box),area,TRUE,TRUE,0);gtk_widget_show(area);
  return G_SOURCE_REMOVE;
}
static gboolean remove_area(gpointer p){
  GError *err=gtk_gl_area_get_error(GTK_GL_AREA(area));if(err){printf("GL error: %s\n",err->message);failures++;}
  phase=2;gtk_widget_destroy(area);gtk_widget_queue_draw(win);return G_SOURCE_REMOVE;
}
static gboolean done(gpointer p){gtk_main_quit();return G_SOURCE_REMOVE;}
int main(int argc,char **argv){gtk_init(&argc,&argv);win=gtk_window_new(GTK_WINDOW_TOPLEVEL);gtk_window_set_title(GTK_WINDOW(win),"GTK3 GL transition probe");gtk_window_set_default_size(GTK_WINDOW(win),360,240);box=gtk_box_new(GTK_ORIENTATION_VERTICAL,4);gtk_container_add(GTK_CONTAINER(win),box);gtk_box_pack_start(GTK_BOX(box),gtk_label_new("Native text + GL"),FALSE,FALSE,0);g_signal_connect_after(win,"draw",G_CALLBACK(draw),NULL);gtk_widget_show_all(win);g_timeout_add(600,add,NULL);g_timeout_add(1800,remove_area,NULL);g_timeout_add(3000,done,NULL);gtk_main();printf("RESULT rendered=%d draw phases=%d/%d/%d failures=%d\n",rendered,seen[0],seen[1],seen[2],failures);return rendered&&seen[0]&&seen[1]&&seen[2]&&!failures?0:3;}