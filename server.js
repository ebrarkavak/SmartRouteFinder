const http = require("http");
const fs = require("fs");
const path = require("path");
const { execFile } = require("child_process");

const root = path.join(__dirname, "public");
const binaryPath = path.join(__dirname, "SmartRouteFinder");

function sendJson(res, statusCode, payload) {
    res.writeHead(statusCode, { "Content-Type": "application/json; charset=utf-8" });
    res.end(JSON.stringify(payload));
}

function runBinary(args, res) {
    execFile(binaryPath, args, { timeout: 5000 }, (error, stdout) => {
        if (error) {
            sendJson(res, 500, { error: "C++ programı çalıştırılamadı." });
            return;
        }
        res.writeHead(200, { "Content-Type": "application/json; charset=utf-8" });
        res.end(stdout);
    });
}

const server = http.createServer((req, res) => {
    const parsedUrl = new URL(req.url, "http://localhost:3000");

    if (req.method === "POST" && parsedUrl.pathname === "/api/route") {
        let body = "";
        req.on("data", chunk => (body += chunk));
        req.on("end", () => {
            try {
                const { start, end, algorithm } = JSON.parse(body);
                const allowedCities = [
                    "Istanbul", "Ankara", "Bursa",
                    "Eskisehir", "Izmir", "Kocaeli"
                ];
                const allowedAlgorithms = ["dijkstra", "bfs", "dfs"];

                if (
                    !allowedCities.includes(start) ||
                    !allowedCities.includes(end) ||
                    !allowedAlgorithms.includes(algorithm)
                ) {
                    sendJson(res, 400, { error: "Geçersiz seçim." });
                    return;
                }

                runBinary([algorithm, start, end], res);
            } catch {
                sendJson(res, 400, { error: "Geçersiz istek." });
            }
        });
        return;
    }

    if (req.method === "GET" && parsedUrl.pathname === "/api/autocomplete") {
        const prefix = (parsedUrl.searchParams.get("prefix") || "").trim();
        runBinary(["autocomplete", prefix], res);
        return;
    }

    if (req.method === "GET" && parsedUrl.pathname === "/api/sort") {
        const method = parsedUrl.searchParams.get("method") || "merge";
        if (method !== "merge" && method !== "quick") {
            sendJson(res, 400, { error: "Geçersiz sıralama yöntemi." });
            return;
        }
        runBinary(["sort", method], res);
        return;
    }

    if (req.method === "GET" && parsedUrl.pathname === "/api/search") {
        const target = (parsedUrl.searchParams.get("city") || "").trim();
        if (!target) {
            sendJson(res, 400, { error: "Aranacak şehir girin." });
            return;
        }
        runBinary(["search", target], res);
        return;
    }

    const requestedPath = parsedUrl.pathname === "/"
        ? "index.html"
        : decodeURIComponent(parsedUrl.pathname.slice(1));

    const filePath = path.resolve(root, requestedPath);

    if (!filePath.startsWith(root + path.sep)) {
        res.writeHead(403);
        res.end("Forbidden");
        return;
    }

    const types = {
        ".html": "text/html; charset=utf-8",
        ".css": "text/css; charset=utf-8",
        ".js": "application/javascript; charset=utf-8"
    };

    fs.readFile(filePath, (error, content) => {
        if (error) {
            res.writeHead(404);
            res.end("Dosya bulunamadı.");
            return;
        }

        res.writeHead(200, {
            "Content-Type": types[path.extname(filePath)] || "text/plain; charset=utf-8"
        });
        res.end(content);
    });
});

server.listen(3000, () => {
    console.log("Smart Route Finder: http://localhost:3000");
});