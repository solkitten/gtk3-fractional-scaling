#include <gtk/gtk.h>
#include <stdio.h>
#include <math.h>
static GtkWidget *win,*popup; static int stage;static gboolean saw[3]; static int failures;
static gboolean draw(GtkWidget *w,cairo_t *cr,gpointer data){double x,y;cairo_surface_get_device_scale(cairo_get_group_target(cr),&x,&y);if(!saw[stage]){printf("stage %d GTK int %d Cairo %.2f %.2f\n",stage,gtk_widget_get_scale_factor(w),x,y);fflush(stdout);saw[stage]=TRUE;}if(x!=1.5||y!=1.5) failures++;return FALSE;}
static gboolean hide(gpointer p){gtk_widget_hide(win);stage=1;return G_SOURCE_REMOVE;}
static gboolean show(gpointer p){gtk_widget_show_all(win);return G_SOURCE_REMOVE;}
static gboolean open_popup(gpointer p){stage=2;popup=gtk_window_new(GTK_WINDOW_TOPLEVEL);gtk_window_set_transient_for(GTK_WINDOW(popup),GTK_WINDOW(win));gtk_window_set_default_size(GTK_WINDOW(popup),201,117);gtk_container_add(GTK_CONTAINER(popup),gtk_label_new("Transient child"));g_signal_connect_after(popup,"draw",G_CALLBACK(draw),NULL);gtk_widget_show_all(popup);return G_SOURCE_REMOVE;}
static gboolean exit_loop(gpointer p){if(popup)gtk_widget_destroy(popup);gtk_main_quit();return G_SOURCE_REMOVE;}
int main(int argc,char **argv){gtk_init(&argc,&argv);win=gtk_window_new(GTK_WINDOW_TOPLEVEL);gtk_window_set_title(GTK_WINDOW(win),"GTK3 lifetime probe");gtk_window_set_default_size(GTK_WINDOW(win),301,219);gtk_container_add(GTK_CONTAINER(win),gtk_button_new_with_label("Lifecycle"));g_signal_connect_after(win,"draw",G_CALLBACK(draw),NULL);gtk_widget_show_all(win);g_timeout_add(400,hide,NULL);g_timeout_add(700,show,NULL);g_timeout_add(1200,open_popup,NULL);g_timeout_add(2200,exit_loop,NULL);gtk_main();printf("saw stages %d %d %d failures=%d\n",saw[0],saw[1],saw[2],failures);return !(saw[0]&&saw[1]&&saw[2]&&!failures);}
