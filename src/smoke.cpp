#include "vise.h"
#include <windows.h>
#include <cstdio>
static bool registered=false;
static vise_status_t VISE_CALL reg(void*,vise_hud_fn fn,void* user,vise_handle_t* out){
 registered=true;out->id=1;fn(user,nullptr);return VISE_OK;
}
static vise_status_t VISE_CALL unreg(void*,vise_handle_t){ registered=false;return VISE_OK;}
int main(){
 auto lib=LoadLibraryW(L".\\CardLabPanel.asi");if(!lib)return 1;
 auto start=(vise_plugin_entry_fn)GetProcAddress(lib,"vise_plugin_init");
 auto stop=(vise_plugin_shutdown_fn)GetProcAddress(lib,"vise_plugin_shutdown");
 if(!start||!stop)return 2;
 vise_host_api_v1 h{};h.size=sizeof(h);h.abi_major=1;h.abi_minor=10;h.register_hud=reg;h.unregister_hud=unreg;
 vise_plugin_info_v1 info{};info.size=sizeof(info);
 if(start(&h,&info)!=VISE_OK||!registered)return 3;
 Sleep(350);stop(&h);if(registered)return 4;
 FreeLibrary(lib);puts("Plugin load, registration and shutdown passed");
}
