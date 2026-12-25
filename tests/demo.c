#include <gtk/gtk.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int draws, failures;
static double expected;
static GtkWidget *win;
static const char *png_path;
static gboolean draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
  (void)widget; (void)data;
  double sx, sy;
  cairo_surface_t *surface=cairo_get_group_target(cr);
  cairo_surface_get_device_scale(surface,&sx,&sy);
  GtkAllocation a;
  gtk_widget_get_allocation(win,&a);
  printf("DRAW %d window=%dx%d scale=%.3fx%.3f cairo_type=%d",
      ++draws,a.width,a.height,sx,sy,cairo_surface_get_type(surface));
  if(cairo_surface_get_type(surface)==CAIRO_SURFACE_TYPE_IMAGE)
    printf(" raster=%dx%d",cairo_image_surface_get_width(surface),cairo_image_surface_get_height(surface));
  printf("\n"); fflush(stdout);
  if(fabs(sx-expected)>0.001||fabs(sy-expected)>0.001) failures++;
  if(png_path && cairo_surface_get_type(surface)==CAIRO_SURFACE_TYPE_IMAGE)
    cairo_surface_write_to_png(surface,png_path);
  return FALSE;
}
static gboolean resize(gpointer unused) {
  (void)unused; gtk_window_resize(GTK_WINDOW(win), 503, 301); return G_SOURCE_REMOVE;
}
static gboolean finish(gpointer unused) {
  (void)unused; gtk_main_quit(); return G_SOURCE_REMOVE;
}
int main(int argc,char **argv) {
  expected = argc>1?atof(argv[1]):1.5;
  png_path=argc>2?argv[2]:NULL;
  gtk_init(&argc,&argv);
  win=gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(win),g_getenv("GTK_PROBE_TITLE")?g_getenv("GTK_PROBE_TITLE"):"GTK3 fractional DPI probe");
  gtk_window_set_default_size(GTK_WINDOW(win),420,250);
  GtkWidget *box=gtk_box_new(GTK_ORIENTATION_VERTICAL,8);
  gtk_container_set_border_width(GTK_CONTAINER(box),12);
  gtk_container_add(GTK_CONTAINER(win),box);
  GtkWidget *label=gtk_label_new("Fractional scaling — native GTK3");
  gtk_box_pack_start(GTK_BOX(box),label,FALSE,FALSE,0);
  gtk_box_pack_start(GTK_BOX(box),gtk_entry_new(),FALSE,FALSE,0);
  gtk_box_pack_start(GTK_BOX(box),gtk_button_new_with_label("Native button"),FALSE,FALSE,0);
  gtk_box_pack_start(GTK_BOX(box),gtk_check_button_new_with_label("Checkbox"),FALSE,FALSE,0);
  gtk_box_pack_start(GTK_BOX(box),gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL,0,100,1),TRUE,TRUE,0);
  g_signal_connect_after(win,"draw",G_CALLBACK(draw),NULL);
  g_signal_connect(win,"destroy",G_CALLBACK(gtk_main_quit),NULL);
  gtk_widget_show_all(win);
  g_timeout_add(600,resize,NULL);
  g_timeout_add(g_getenv("GTK_PROBE_HOLD_MS")?(guint)atoi(g_getenv("GTK_PROBE_HOLD_MS")):1800,finish,NULL);
  gtk_main();
  printf("RESULT draws=%d failures=%d expected=%.3f\n",draws,failures,expected);
  return draws>=2 && !failures?0:2;
}