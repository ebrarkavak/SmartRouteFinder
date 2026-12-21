const coordinates = {
    Istanbul: [41.0082, 28.9784],
    Ankara: [39.9334, 32.8597],
    Bursa: [40.1885, 29.0610],
    Eskisehir: [39.7767, 30.5206],
    Izmir: [38.4237, 27.1428],
    Kocaeli: [40.7654, 29.9408]
};

const names = {
    Istanbul: "İstanbul",
    Ankara: "Ankara",
    Bursa: "Bursa",
    Eskisehir: "Eskişehir",
    Izmir: "İzmir",
    Kocaeli: "Kocaeli"
};

const roads = [
    ["Istanbul", "Ankara", 450],
    ["Istanbul", "Bursa", 155],
    ["Istanbul", "Kocaeli", 95],
    ["Bursa", "Eskisehir", 150],
    ["Eskisehir", "Ankara", 230],
    ["Bursa", "Izmir", 330],
    ["Izmir", "Eskisehir", 420],
    ["Kocaeli", "Ankara", 350]
];

const mapEl = document.getElementById("map");
let activePath = [];
let leafletMap = null;
let routePolyline = null;
let baseLines = [];
let cityMarkers = [];

function drawLeafletBaseNetwork() {
    if (!leafletMap) return;

    baseLines.forEach(line => leafletMap.removeLayer(line));
    baseLines = [];
    cityMarkers.forEach(m => leafletMap.removeLayer(m));
    cityMarkers = [];

    for (const [a, b, km] of roads) {
        const line = L.polyline([coordinates[a], coordinates[b]], {
            color: "#6b726b",
            weight: 2,
            dashArray: "5, 6",
            opacity: 0.75
        }).addTo(leafletMap);
        line.bindTooltip(`${names[a]} - ${names[b]} (${km} km)`);
        baseLines.push(line);
    }

    for (const [city, pos] of Object.entries(coordinates)) {
        let fillColor = "#647c68";
        if (activePath[0] === city) fillColor = "#2f5236";
        if (activePath[activePath.length - 1] === city) fillColor = "#bd795e";

        const marker = L.circleMarker(pos, {
            radius: 7,
            color: "#292d2a",
            fillColor,
            fillOpacity: 1,
            weight: 2
        }).addTo(leafletMap);
        marker.bindTooltip(names[city]);
        cityMarkers.push(marker);
    }
}

function drawLeafletRoute(path) {
    if (!leafletMap) return;

    if (routePolyline) {
        leafletMap.removeLayer(routePolyline);
        routePolyline = null;
    }

    const latLngs = path.map(city => coordinates[city]).filter(Boolean);
    if (latLngs.length > 1) {
        routePolyline = L.polyline(latLngs, {
            color: "#3b6e4c",
            weight: 5,
            opacity: 0.95
        }).addTo(leafletMap);

        leafletMap.fitBounds(routePolyline.getBounds(), { padding: [90, 90] });
    }

    drawLeafletBaseNetwork();
}

function initRealMap() {
    if (typeof L === "undefined" || !mapEl) return;

    leafletMap = L.map("map").setView([39.65, 30.8], 6);

    L.tileLayer("https://tile.openstreetmap.org/{z}/{x}/{y}.png", {
        attribution: "&copy; OpenStreetMap contributors",
        maxZoom: 19
    }).addTo(leafletMap);

    drawLeafletBaseNetwork();

    setTimeout(() => {
        if (leafletMap) leafletMap.invalidateSize();
    }, 250);
}

initRealMap();

const findBtn = document.getElementById("findRoute");
const resultDiv = document.getElementById("result");

if (findBtn && resultDiv) {
    findBtn.addEventListener("click", async () => {
        const start = document.getElementById("start").value;
        const end = document.getElementById("end").value;
        const algorithm = document.getElementById("algorithm").value;

        if (start === end) {
            resultDiv.textContent = "Başlangıç ve hedef farklı olmalıdır.";
            return;
        }

        resultDiv.textContent = "Hesaplanıyor...";

        try {
            const res = await fetch("/api/route", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify({ start, end, algorithm })
            });

            const rawText = await res.text();
            let data;
            try {
                data = JSON.parse(rawText);
            } catch {
                throw new Error("Geçersiz JSON yanıtı: " + rawText);
            }

            if (!res.ok || !data.found) {
                resultDiv.textContent = data.error || "Rota bulunamadı.";
                return;
            }

            activePath = data.path;
            drawLeafletRoute(data.path);

            const routeText = data.path.map(c => names[c] || c).join(" → ");
            const distText = data.distance >= 0
                ? `<p><strong>Toplam mesafe:</strong> ${data.distance} km</p>`
                : "";

            resultDiv.innerHTML = `
                <p><strong>Algoritma:</strong> ${algorithm.toUpperCase()}</p>
                ${distText}
                <p><strong>Güzergâh:</strong> ${routeText}</p>
            `;
        } catch (err) {
            resultDiv.textContent = "Hata: " + err.message;
        }
    });
}

const cityQueryInput = document.getElementById("cityQuery");
const autocompleteBtn = document.getElementById("autocompleteBtn");
const binarySearchBtn = document.getElementById("binarySearchBtn");
const mergeSortBtn = document.getElementById("mergeSortBtn");
const quickSortBtn = document.getElementById("quickSortBtn");
const dsOutput = document.getElementById("dsOutput");

function formatCityList(list) {
    if (!Array.isArray(list) || list.length === 0) return "Eşleşme yok.";
    return list.map(c => names[c] || c).join(", ");
}

async function runDsQuery(url, onSuccess) {
    if (!dsOutput) return;
    dsOutput.textContent = "Sorgulanıyor...";
    try {
        const res = await fetch(url);
        const data = await res.json();
        if (!res.ok || data.error) {
            dsOutput.textContent = data.error || "İşlem başarısız.";
            return;
        }
        onSuccess(data);
    } catch (err) {
        dsOutput.textContent = "Hata: " + err.message;
    }
}

if (autocompleteBtn && cityQueryInput) {
    autocompleteBtn.addEventListener("click", () => {
        const prefix = encodeURIComponent(cityQueryInput.value.trim());
        runDsQuery(`/api/autocomplete?prefix=${prefix}`, data => {
            dsOutput.innerHTML = `<strong>Trie:</strong> ${formatCityList(data.matches)}`;
        });
    });
}

if (binarySearchBtn && cityQueryInput) {
    binarySearchBtn.addEventListener("click", () => {
        const raw = cityQueryInput.value.trim();
        if (!raw) {
            dsOutput.textContent = "Aramak için bir şehir yazın.";
            return;
        }
        const city = encodeURIComponent(raw);
        runDsQuery(`/api/search?city=${city}`, data => {
            dsOutput.innerHTML = data.found
                ? `<strong>Binary Search:</strong> ${names[raw] || raw} bulundu (indeks: ${data.index}).`
                : `<strong>Binary Search:</strong> "${raw}" bulunamadı.`;
        });
    });
}

async function handleSort(method) {
    runDsQuery(`/api/sort?method=${encodeURIComponent(method)}`, data => {
        const label = method === "merge" ? "Merge Sort" : "Quick Sort";
        dsOutput.innerHTML = `<strong>${label}:</strong> ${formatCityList(data.cities)}`;
    });
}

if (mergeSortBtn) mergeSortBtn.addEventListener("click", () => handleSort("merge"));
if (quickSortBtn) quickSortBtn.addEventListener("click", () => handleSort("quick"));