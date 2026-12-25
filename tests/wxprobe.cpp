#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
static int failed=1;
static double expected;
static bool measured=false;
class Probe : public wxApp {
public:
 bool OnInit() override {
  expected=atof(getenv("GDK_FRACTIONAL_SCALE")?getenv("GDK_FRACTIONAL_SCALE"):"1");
  auto f=new wxFrame(nullptr,wxID_ANY,"GTK3 FRACTIONAL DPI RULER",wxDefaultPosition,wxSize(400,300),wxDEFAULT_FRAME_STYLE);
  auto bar=new wxMenuBar; auto menu=new wxMenu; menu->Append(wxID_EXIT,"Exit"); bar->Append(menu,"File"); f->SetMenuBar(bar);
  auto p=new wxPanel(f); p->SetBackgroundColour(*wxBLACK);
  auto t=new wxStaticText(p,wxID_ANY,"Native wxGTK label",wxPoint(20,20)); t->SetForegroundColour(*wxWHITE);
  auto b=new wxButton(p,wxID_ANY,"Button",wxPoint(20,60),wxSize(100,32));
  p->Bind(wxEVT_LEFT_DOWN,[](wxMouseEvent &e){printf("wx-click=%d,%d\n",e.GetX(),e.GetY());fflush(stdout);});
  p->Bind(wxEVT_PAINT,[p,f,t,b,bar](wxPaintEvent&){
    wxPaintDC dc(p); const double s=dc.GetContentScaleFactor();
    wxBitmap bm; bm.CreateWithDIPSize(wxSize(100,40),s); wxMemoryDC m(bm); m.SetBackground(wxBrush(wxColour(255,0,255))); m.Clear(); m.SelectObject(wxNullBitmap);
    dc.DrawBitmap(bm,20,110);
    if(measured) return;
    measured=true;
    const auto dpi=p->GetDPI(); const auto phys=p->ToPhys(wxSize(100,40));
    failed = fabs(s-expected)>.001 || fabs(p->GetContentScaleFactor()-expected)>.001 || bm.GetWidth()!=int(round(100*expected)) || bm.GetHeight()!=int(round(40*expected)) || phys.x!=bm.GetWidth() || bm.GetLogicalWidth()!=100;
    printf("wx scale=%.3f dc=%.3f dpi=%dx%d DIP=100 physical=%dx%d bitmap=%dx%d logical=%.3fx%.3f label=%dx%d button=%dx%d menu=%dx%d frame-client=%dx%d panel=%dx%d failed=%d\n",p->GetContentScaleFactor(),s,dpi.x,dpi.y,phys.x,phys.y,bm.GetWidth(),bm.GetHeight(),bm.GetLogicalWidth(),bm.GetLogicalHeight(),t->GetSize().x,t->GetSize().y,b->GetSize().x,b->GetSize().y,bar->GetSize().x,bar->GetSize().y,f->GetClientSize().x,f->GetClientSize().y,p->GetSize().x,p->GetSize().y,failed); fflush(stdout);
    wxBitmap frame; frame.CreateWithDIPSize(wxSize(640,360),s); wxMemoryDC render(frame);
    render.SetBackground(*wxBLACK_BRUSH);render.SetTextForeground(*wxWHITE);render.SetFont(p->GetFont());
    constexpr int frames=40; auto now=std::chrono::steady_clock::now();
    for(int i=0;i<frames;++i){render.Clear();for(int y=0;y<360;y+=18)render.DrawText("Toolkit! fractional rendering performance 0123456789",4,y);}
    auto elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-now).count();
    printf("raster-cpu mean-ms=%.3f frames=%d bitmap=%dx%d\n",elapsed/frames,frames,frame.GetWidth(),frame.GetHeight());fflush(stdout);
  });
  f->SetClientSize(400,300); f->Show();
  auto timer=new wxTimer(f);
  f->Bind(wxEVT_TIMER,[f,timer](wxTimerEvent&){ timer->Stop();delete timer;f->Close();});
  timer->StartOnce(4500);
  return true;
 }
};
wxIMPLEMENT_APP_NO_MAIN(Probe);
int main(int argc,char **argv){int rc=wxEntry(argc,argv);return rc?rc:failed;}
