# SmartRouteFinder

Graf veri yapısı ve yol bulma algoritmaları (Dijkstra, BFS, DFS) kullanılarak geliştirilmiş rota bulma uygulaması.

## Özellikler

- **Graf Veri Yapısı (C++):** Komşuluk listesi (`unordered_map` + `Edge` yapısı) ile konum ve mesafe yönetimi.
- **Algoritmalar:**
  - **Dijkstra:** Kenar ağırlıklarına (mesafe) göre en kısa güzergâhı bulur.
  - **BFS (Breadth-First Search):** Genişlik öncelikli arama ile yol arar.
  - **DFS (Depth-First Search):** Derinlik öncelikli arama ile yol arar.
- **Arayüz ve Sunucu:** Node.js HTTP sunucusu üzerinden C++ ikili dosyasını çalıştırır ve sonucu arayüz/harita üzerinde gösterir.

## Proje Yapısı

```text
SmartRouteFinder/
├── include/
│   └── Graph.h
├── src/
│   ├── Graph.cpp
│   ├── Dijkstra.cpp
│   ├── BFS.cpp
│   ├── DFS.cpp
│   └── main.cpp
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── docs/
├── server.js
└── README.md
