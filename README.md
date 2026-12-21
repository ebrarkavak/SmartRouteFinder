# SmartRouteFinder

C++17, Node.js ve HTML/CSS/JavaScript (Leaflet + OpenStreetMap) kullanılarak geliştirilmiş, graf veri yapısı ve temel arama/sıralama algoritmalarını harita üzerinde görselleştiren rota bulma ve şehir sorgulama uygulamasıdır.

## Özellikler

- **Graf Veri Yapısı (C++):** Komşuluk listesi (`unordered_map` + `Edge` yapısı) ile konum ve mesafe yönetimi; bulunan rota üzerinden toplam mesafe hesaplama desteği.
- **Yol Bulma ve Arama Algoritmaları:**
  - **Dijkstra:** Öncelik kuyruğu (min-heap) kullanarak kenar ağırlıklarına (mesafe) göre en kısa güzergâhı bulur.
  - **BFS (Breadth-First Search):** Kuyruk (`queue`) yapısı ile genişlik öncelikli arama yapar ve rota mesafesini hesaplar.
  - **DFS (Depth-First Search):** Yığın (`stack`) yapısı ile derinlik öncelikli arama yapar ve rota mesafesini hesaplar.
- **Trie (Önek Ağacı & Otomatik Tamamlama):** Şehir adlarını ekleyip önek (`prefix`) bazlı otomatik tamamlama ve arama sağlar.
- **Sıralama ve İkili Arama:**
  - **Merge Sort:** Şehir listesini alfabetik olarak sıralar.
  - **Quick Sort:** Şehir listesini alfabetik olarak sıralamak için alternatif yöntem sunar.
  - **Binary Search:** Sıralanmış şehir listesinde hedef şehri arar.
- **Web Arayüzü ve Sunucu:** Node.js HTTP sunucusu (`server.js`) üzerinden derlenen `SmartRouteFinder` ikili dosyasını çalıştırır; sonuçları harita ve arayüz panellerinde gösterir.

## Proje Yapısı

```text
SmartRouteFinder/
├── include/
│   ├── Graph.h
│   └── Trie.h
├── src/
│   ├── Graph.cpp
│   ├── Trie.cpp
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
