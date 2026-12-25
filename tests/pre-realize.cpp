#include <wx/wx.h>
#include <gtk/gtk.h>
#include <cstdio>
#include <cmath>
#include <cstdlib>
static int failed;
class Probe : public wxApp {
 public: bool OnInit() override {
  auto f=new wxFrame(nullptr,wxID_ANY,"Never shown"); auto p=new wxPanel(f);
  double expected=atof(getenv("GDK_FRACTIONAL_SCALE")?getenv("GDK_FRACTIONAL_SCALE"):"1");
  auto print=[&](const char* when){
    auto g=(GtkWidget*)p->GetHandle();
    printf("%s gtk_realized=%d window=%p wx scale=%.3f toolbar24px logical=%d\n",when,gtk_widget_get_realized(g),gtk_widget_get_window(g),p->GetContentScaleFactor(),p->FromPhys(24));
    failed |= fabs(p->GetContentScaleFactor()-expected)>.001 || p->FromPhys(24)!=(int)round(24/expected);
  };
  print("pre-realize"); gtk_widget_realize((GtkWidget*)f->GetHandle()); gtk_widget_realize((GtkWidget*)p->GetHandle()); print("post-realize");
  wxBitmap bmp;bmp.CreateWithDIPSize(wxSize(101,41),p->GetContentScaleFactor()); printf("odd bitmap physical=%dx%d logical=%.3fx%.3f rounded logical=%dx%d\n",bmp.GetWidth(),bmp.GetHeight(),bmp.GetLogicalWidth(),bmp.GetLogicalHeight(),bmp.GetLogicalSize().x,bmp.GetLogicalSize().y);
  failed |= bmp.GetWidth()!=(int)round(101*expected) || bmp.GetHeight()!=(int)round(41*expected);
  printf("failures=%d\n",failed); f->Destroy(); return false;
 }
};
wxIMPLEMENT_APP_NO_MAIN(Probe); int main(int argc,char**argv){wxEntry(argc,argv);return failed;}
