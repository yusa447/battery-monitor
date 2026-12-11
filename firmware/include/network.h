// network.h - Wi-Fi AP ve HTTP sunucusu (Görev 2 sahibi)
#pragma once

// Şifreli AP'yi (192.168.4.1) ve WebServer(80)'i kurar. Başarıda true.
bool beginNetwork();

// Ana döngüde HTTP isteklerini işler. Bloklamaz.
void handleNetwork();
