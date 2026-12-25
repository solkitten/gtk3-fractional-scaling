#include <gtk/gtk.h>
#include <stdio.h>
#include <math.h>
extern double gdk_window_get_render_scale(GdkWindow*);
int main(int argc,char **argv){
 gtk_init(&argc,&argv); GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); gtk_widget_realize(w);
 GdkWindow *gw=gtk_widget_get_window(w);
 cairo_surface_t *s=gdk_window_create_similar_image_surface(gw,CAIRO_FORMAT_ARGB32,30,30,0);
 double sx,sy;cairo_surface_get_device_scale(s,&sx,&sy);
 double exact=gdk_window_get_render_scale(gw);int legacy=gtk_widget_get_scale_factor(w);
 printf("render-scale=%.3f legacy=%d implicit-image-scale=%.3f/%.3f\n",exact,legacy,sx,sy);
 int ok=fabs(exact-1.5)<.001 && legacy==1 && fabs(sx-legacy)<.001 && fabs(sy-legacy)<.001;
 cairo_surface_destroy(s); gtk_widget_destroy(w);
 return !ok;
}