
const http = require("http");
const fs = require("fs");
const path = require("path");
const { execFile } = require("child_process");

const root = path.join(__dirname, "public");

const server = http.createServer((req, res) => {

    if (req.method === "POST" && req.url === "/api/route") {

        let body = "";

        req.on("data", chunk => body += chunk);

        req.on("end", () => {
            try {
                const { start, end, algorithm } = JSON.parse(body);

                const allowedCities = [
                    "Istanbul", "Ankara", "Bursa",
                    "Eskisehir", "Izmir", "Kocaeli"
                ];

                const allowedAlgorithms = [
                    "dijkstra", "bfs", "dfs"
                ];

                if (
                    !allowedCities.includes(start) ||
                    !allowedCities.includes(end) ||
                    !allowedAlgorithms.includes(algorithm)
                ) {
                    res.writeHead(400, {
                        "Content-Type": "application/json"
                    });
                    res.end(JSON.stringify({
                        error: "Geçersiz seçim."
                    }));
                    return;
                }

                execFile(
                    path.join(__dirname, "SmartRouteFinder"),
                    [algorithm, start, end],
                    { timeout: 5000 },
                    (error, stdout) => {

                        if (error) {
                            res.writeHead(500);
                            res.end(JSON.stringify({
                                error: "C++ programı çalıştırılamadı."
                            }));
                            return;
                        }

                        res.writeHead(200, {
                            "Content-Type": "application/json"
                        });

                        res.end(stdout);
                    }
                );

            } catch (error) {
                res.writeHead(400, {
                    "Content-Type": "application/json"
                });
                res.end(JSON.stringify({
                    error: "Geçersiz istek."
                }));
            }
        });

        return;
    }

    const requestedPath = req.url === "/"
        ? "index.html"
        : decodeURIComponent(req.url.slice(1));

    const filePath = path.resolve(root, requestedPath);

    if (!filePath.startsWith(root + path.sep)) {
        res.writeHead(403);
        res.end("Forbidden");
        return;
    }

    const types = {
        ".html": "text/html",
        ".css": "text/css",
        ".js": "application/javascript"
    };

    fs.readFile(filePath, (error, content) => {

        if (error) {
            res.writeHead(404);
            res.end("Dosya bulunamadı.");
            return;
        }

        res.writeHead(200, {
            "Content-Type":
                types[path.extname(filePath)] || "text/plain"
        });

        res.end(content);
    });
});

server.listen(3000, () => {
    console.log("Smart Route Finder: http://localhost:3000");
});
