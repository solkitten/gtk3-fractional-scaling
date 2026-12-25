#include <gtk/gtk.h>
#include <gdk/gdkwayland.h>
#include <wayland-client.h>
#include "viewporter-client-protocol.h"
#include <stdio.h>
#include <string.h>
static struct wp_viewporter *viewporter;
static void global_added(void *data,struct wl_registry *registry,uint32_t name,const char *interface,uint32_t version) {
  if(strcmp(interface,"wp_viewporter")==0)
    viewporter=wl_registry_bind(registry,name,&wp_viewporter_interface,1);
}
static void global_removed(void *data,struct wl_registry *registry,uint32_t name) {}
static const struct wl_registry_listener reg_listener={global_added,global_removed};
int main(int argc,char **argv){
  gtk_init(&argc,&argv);
  GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_widget_realize(w);
  GdkWindow *gw=gtk_widget_get_window(w);
  gdk_wayland_window_set_use_custom_surface(gw);
  struct wl_display *d=gdk_wayland_display_get_wl_display(gdk_display_get_default());
  struct wl_registry *r=wl_display_get_registry(d);
  wl_registry_add_listener(r,&reg_listener,NULL);
  wl_display_roundtrip(d);
  if(!viewporter)return 3;
  struct wp_viewport *v=wp_viewporter_get_viewport(viewporter,gdk_wayland_window_get_wl_surface(gw));
  int result=wl_display_roundtrip(d);
  const struct wl_interface *iface=NULL; uint32_t object=0;
  if(result<0){printf("roundtrip=%d protocol_error=%u object=%u\n",result,wl_display_get_protocol_error(d,&iface,&object),object);fflush(stdout);return 2;}
  puts("custom viewport created successfully");
  wp_viewport_destroy(v);wp_viewporter_destroy(viewporter);wl_registry_destroy(r);gtk_widget_destroy(w);
  return 0;
}