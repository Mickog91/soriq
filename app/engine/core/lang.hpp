// Langue des textes montrés à l'utilisateur (messages du moteur, menu près de l'horloge, fenêtres) : français ou anglais.
// Les deux versions sont écrites côte à côte : TR("français", "English"). La page, elle, est générée par tools/ui_en.js.
#pragma once
#include <atomic>
namespace soriq { namespace lang {
inline std::atomic<bool> gEnglish{false};
}}
#define TR(fr, en) (::soriq::lang::gEnglish.load() ? (en) : (fr))
#define TRW(fr, en) (::soriq::lang::gEnglish.load() ? (en) : (fr))
