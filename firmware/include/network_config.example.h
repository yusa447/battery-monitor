// network_config.example.h - Ağ ayarı şablonu (Görev 2)
//
// Kendi şifreni kullanmak için:
//   1. Bu dosyayı network_config.h adıyla kopyala.
//   2. network_config.h dosyasını .gitignore'a ekle (şifre repoya girmesin).
// network_config.h yoksa derleme bu şablonu kullanır; şablon şifresi herkesçe bilinir,
// gerçek cihazda mutlaka değiştir.
#pragma once

namespace NetConfig {

constexpr char AP_SSID[] = "Pil-Takip";
// WPA2: 8-63 karakter.
constexpr char AP_PASSWORD[] = "degistir-beni-1234";

static_assert(sizeof(AP_PASSWORD) - 1 >= 8, "AP sifresi en az 8 karakter olmali");
static_assert(sizeof(AP_PASSWORD) - 1 <= 63, "AP sifresi en fazla 63 karakter olmali");

}  // namespace NetConfig
