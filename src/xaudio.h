// Som com XAudio2 (Xbox e Windows).
#pragma once
#include "base.h"
#include <xaudio2.h>
struct SomXA:IXAudio2VoiceCallback{IXAudio2*x=0;IXAudio2MasteringVoice*m=0;IXAudio2SourceVoice*v=0;Jogo*g=0;std::vector<float> b[3];int k=0;
  void enche(){somJogo(g,b[k].data(),960);XAUDIO2_BUFFER a{};a.AudioBytes=960*8;a.pAudioData=(const BYTE*)b[k].data();v->SubmitSourceBuffer(&a);k=(k+1)%3;}
  bool inicia(Jogo*j){g=j;for(auto&c:b)c.resize(1920);if(FAILED(XAudio2Create(&x,0,XAUDIO2_DEFAULT_PROCESSOR))||FAILED(x->CreateMasteringVoice(&m)))return false;WAVEFORMATEX f{};f.wFormatTag=3;f.nChannels=2;f.nSamplesPerSec=48000;f.wBitsPerSample=32;f.nBlockAlign=8;f.nAvgBytesPerSec=384000;if(FAILED(x->CreateSourceVoice(&v,&f,0,2.f,this)))return false;for(int i=0;i<3;i++)enche();v->Start();return true;}
  void pausa(bool p){if(x){if(p)x->StopEngine();else x->StartEngine();}}
  void STDMETHODCALLTYPE OnBufferEnd(void*)noexcept override{enche();}void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32)noexcept override{}void STDMETHODCALLTYPE OnVoiceProcessingPassEnd()noexcept override{}void STDMETHODCALLTYPE OnStreamEnd()noexcept override{}void STDMETHODCALLTYPE OnBufferStart(void*)noexcept override{}void STDMETHODCALLTYPE OnLoopEnd(void*)noexcept override{}void STDMETHODCALLTYPE OnVoiceError(void*,HRESULT)noexcept override{}
};
