#include <gtk/gtk.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
extern double gdk_window_get_render_scale(GdkWindow*);
int main(int argc, char **argv){
 gtk_init(&argc,&argv); GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); gtk_widget_realize(w); GdkWindow *gw=gtk_widget_get_window(w);
 int legacy=gtk_widget_get_scale_factor(w);double exact=gdk_window_get_render_scale(gw),sx,sy;
 cairo_surface_t *old=gdk_window_create_similar_image_surface(gw,CAIRO_FORMAT_ARGB32,100*legacy,40*legacy,0);
 cairo_surface_get_device_scale(old,&sx,&sy);
 printf("legacy=%d exact=%.3f default-image physical=%dx%d scale=%.3f logical=%.3fx%.3f\n",legacy,exact,cairo_image_surface_get_width(old),cairo_image_surface_get_height(old),sx,cairo_image_surface_get_width(old)/sx,cairo_image_surface_get_height(old)/sy);
 cairo_surface_t* similar=gdk_window_create_similar_surface(gw,CAIRO_CONTENT_COLOR_ALPHA,101,41);
 cairo_surface_get_device_scale(similar,&sx,&sy);
 printf("similar type=%d scale=%.3f physical=%dx%d logical=%.3fx%.3f\n",cairo_surface_get_type(similar),sx,cairo_image_surface_get_width(similar),cairo_image_surface_get_height(similar),cairo_image_surface_get_width(similar)/sx,cairo_image_surface_get_height(similar)/sy);
 int fail=0;
  double oldx, oldy; cairo_surface_get_device_scale(old,&oldx,&oldy);
  fail |= fabs(oldx-legacy)>.001 || fabs(oldy-legacy)>.001;
  fail |= cairo_image_surface_get_width(similar)!=(int)ceil(101*exact) || cairo_image_surface_get_height(similar)!=(int)ceil(41*exact);
  cairo_surface_destroy(old);cairo_surface_destroy(similar);gtk_widget_destroy(w);
  printf("failures=%d\n",fail);return fail;
}