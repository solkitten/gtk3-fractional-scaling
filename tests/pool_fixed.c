#include <gtk/gtk.h>
#include <stdio.h>
int main(int argc,char **argv){gtk_init(&argc,&argv);GdkWindowAttr a={0};a.width=16384;a.height=16384;a.window_type=GDK_WINDOW_TOPLEVEL;a.wclass=GDK_INPUT_OUTPUT;a.event_mask=GDK_STRUCTURE_MASK;
 GdkWindow *w=gdk_window_new(NULL,&a,0);printf("logical=%dx%d\n",gdk_window_get_width(w),gdk_window_get_height(w));if(gdk_window_get_width(w)!=16384||gdk_window_get_height(w)!=16384)return 3;
 cairo_surface_t *s=gdk_window_create_similar_surface(w,CAIRO_CONTENT_COLOR_ALPHA,1,1);cairo_status_t result=cairo_surface_status(s);printf("surface result = %s\n",cairo_status_to_string(result));cairo_surface_destroy(s);gdk_window_destroy(w);return result!=CAIRO_STATUS_SUCCESS?0:1;}