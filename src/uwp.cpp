// Aplicação para a Xbox (UWP com C++/WinRT), instalada em Developer Mode.
#define NOMINMAX
#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.ApplicationModel.Activation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.Graphics.Display.h>
#include <winrt/Windows.Gaming.Input.h>
#include <winrt/Windows.Storage.h>
#include <fstream>
#include "dx11.h"
#include "xaudio.h"
using namespace winrt;
using namespace Windows::ApplicationModel;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::ApplicationModel::Activation;
using namespace Windows::UI::Core;
using namespace Windows::UI::ViewManagement;
using namespace Windows::Graphics::Display;
namespace GI=Windows::Gaming::Input;
static std::vector<uint8_t> abre(const std::wstring&c){std::ifstream f(c.c_str(),std::ios::binary);return{std::istreambuf_iterator<char>(f),{}};}
static std::wstring largo(const std::string&s){return std::wstring(s.begin(),s.end());}
struct Consola:Plataforma{DX d;std::wstring app,meu;
  Consola(){app=std::wstring(Package::Current().InstalledLocation().Path())+L"\\";meu=std::wstring(Windows::Storage::ApplicationData::Current().LocalFolder().Path())+L"\\";}
  std::vector<uint8_t> le(const std::string&n)override{return abre(app+L"dados\\"+largo(n));}std::vector<uint8_t> leGuardado(const std::string&n)override{return abre(meu+largo(n));}
  void guarda(const std::string&n,const std::vector<uint8_t>&v)override{std::ofstream f((meu+largo(n)).c_str(),std::ios::binary);f.write((const char*)v.data(),v.size());}
  int malha(const Vtx*v,int n,const void*i,int ni,bool g)override{return d.malha(v,n,i,ni,g);}int textura(int w,int h,const uint8_t*p,bool r)override{return d.textura(w,h,p,r);}};
struct App:implements<App,IFrameworkViewSource,IFrameworkView>{
  Consola*p=nullptr;Jogo*g=nullptr;SomXA som;bool visivel=true,fechado=false;GI::Gamepad pads[6]={nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};
  IFrameworkView CreateView(){return *this;}
  void Initialize(CoreApplicationView const&v){v.Activated([](auto&&,auto&&){CoreWindow::GetForCurrentThread().Activate();});CoreApplication::Suspending([this](auto&&,SuspendingEventArgs const&){som.pausa(true);if(p&&p->d.dv){com_ptr<IDXGIDevice3> x;if(SUCCEEDED(p->d.dv->QueryInterface(__uuidof(IDXGIDevice3),x.put_void()))){p->d.cx->ClearState();x->Trim();}}});CoreApplication::Resuming([this](auto&&,auto&&){som.pausa(false);});}
  void Load(hstring const&){}void Uninitialize(){}
  void SetWindow(CoreWindow const&w){w.VisibilityChanged([this](auto&&,VisibilityChangedEventArgs const&a){visivel=a.Visible();});w.Closed([this](auto&&,auto&&){fechado=true;});SystemNavigationManager::GetForCurrentView().BackRequested([](auto&&,BackRequestedEventArgs const&a){a.Handled(true);});try{ApplicationView::GetForCurrentView().SetDesiredBoundsMode(ApplicationViewBoundsMode::UseCoreWindow);}catch(...){}}
  void comandos(Comando*c){auto l=GI::Gamepad::Gamepads();for(auto&s:pads)if(s){bool ha=false;for(auto const&x:l)if(x==s)ha=true;if(!ha)s=nullptr;}for(auto const&x:l){bool ha=false;for(auto&s:pads)if(s==x)ha=true;if(!ha)for(auto&s:pads)if(!s){s=x;break;}}
    for(int i=0;i<6;i++){c[i].b=0;c[i].ligado=pads[i]!=nullptr;if(!pads[i])continue;auto r=pads[i].GetCurrentReading();using G=GI::GamepadButtons;static const struct{G g;uint32_t b;}m[]={{G::A,B_A},{G::B,B_B},{G::X,B_X},{G::Y,B_Y},{G::DPadUp,B_CIMA},{G::DPadDown,B_BAIXO},{G::DPadLeft,B_ESQ},{G::DPadRight,B_DIR},{G::Menu,B_START},{G::View,B_BACK}};for(auto&k:m)if((r.Buttons&k.g)==k.g)c[i].b|=k.b;if(r.LeftThumbstickX<-.55)c[i].b|=B_ESQ;if(r.LeftThumbstickX>.55)c[i].b|=B_DIR;if(r.LeftThumbstickY>.55)c[i].b|=B_CIMA;if(r.LeftThumbstickY<-.55)c[i].b|=B_BAIXO;if(r.LeftTrigger>.3||r.RightTrigger>.3)c[i].b|=B_BUZZ;}}
  void Run(){auto w=CoreWindow::GetForCurrentThread();w.Activate();p=new Consola();auto tam=[&](int&x,int&y){float e=(float)DisplayInformation::GetForCurrentView().RawPixelsPerViewPixel();auto b=w.Bounds();x=std::max(8,(int)(b.Width*e+.5f));y=std::max(8,(int)(b.Height*e+.5f));};int W,H;tam(W,H);if(!p->d.dispositivo()||!p->d.cadeia(reinterpret_cast<IUnknown*>(get_abi(w)),nullptr,W,H)){OutputDebugStringA(p->d.erro.c_str());throw hresult_error(E_FAIL);}
    g=criaJogo(p);som.inicia(g);Quadro q;Comando c[MAX_COMANDOS];LARGE_INTEGER f,a,b;QueryPerformanceFrequency(&f);QueryPerformanceCounter(&a);
    while(!fechado){if(!visivel){w.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessOneAndAllPending);QueryPerformanceCounter(&a);continue;}w.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessAllIfPresent);comandos(c);QueryPerformanceCounter(&b);float dt=std::min(.05f,(float)((double)(b.QuadPart-a.QuadPart)/f.QuadPart));a=b;tam(W,H);q.limpa();passoJogo(g,dt,c,(float)W/H,q);p->d.mostra(q,W,H);}}
};
int __stdcall wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){init_apartment();CoreApplication::Run(make<App>());return 0;}
