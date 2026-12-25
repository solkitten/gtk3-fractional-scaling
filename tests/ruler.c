#include <gtk/gtk.h>
#include <stdio.h>
extern double gdk_window_get_render_scale(GdkWindow*);
static int painted;
static gboolean draw(GtkWidget *w,cairo_t *cr,gpointer data) {
  GtkAllocation a;
  gtk_widget_get_allocation(w,&a);
  cairo_surface_t *s=cairo_get_group_target(cr); double x,y;
  cairo_surface_get_device_scale(s,&x,&y);
  cairo_set_source_rgb(cr,0,0,0); cairo_paint(cr);
  cairo_set_source_rgb(cr,1,1,1); cairo_rectangle(cr,20,20,100,40); cairo_fill(cr);
  if (!painted++) { printf("ruler logical=%dx%d GTK legacy=%d exact=%.3f cairo=%.3f physical=%dx%d\n",a.width,a.height,gtk_widget_get_scale_factor(w),gdk_window_get_render_scale(gtk_widget_get_window(w)),x,cairo_image_surface_get_width(s),cairo_image_surface_get_height(s)); fflush(stdout); }
  return FALSE;
}
static gboolean pressed(GtkWidget *w,GdkEventButton *e,gpointer data) {
 printf("click x=%.3f y=%.3f button=%u\n",e->x,e->y,e->button); fflush(stdout); return TRUE;
}
static gboolean quit(gpointer data){gtk_main_quit();return G_SOURCE_REMOVE;}
int main(int argc,char **argv){
 gtk_init(&argc,&argv); GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL);
 gtk_window_set_title(GTK_WINDOW(w),"GTK3 FRACTIONAL DPI RULER");
 gtk_window_set_decorated(GTK_WINDOW(w),FALSE); gtk_window_set_default_size(GTK_WINDOW(w),400,300);
 gtk_window_set_resizable(GTK_WINDOW(w),FALSE); gtk_window_set_accept_focus(GTK_WINDOW(w),TRUE);
 gtk_widget_add_events(w,GDK_BUTTON_PRESS_MASK); g_signal_connect(w,"button-press-event",G_CALLBACK(pressed),NULL); g_signal_connect_after(w,"draw",G_CALLBACK(draw),NULL); gtk_widget_show(w); gtk_window_present(GTK_WINDOW(w)); g_timeout_add(4000,quit,NULL); gtk_main(); return !painted;
}