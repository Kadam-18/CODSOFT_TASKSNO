#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct RGB {
    int r = 0;
    int g = 0;
    int b = 0;
};

struct Image {
    int width = 0;
    int height = 0;
    int maxval = 255;
    std::vector<RGB> pixels;
};

int clampInt(int v, int lo, int hi) {
    return std::max(lo, std::min(hi, v));
}

bool skipCommentsAndWhitespace(std::istream& in, std::string& token) {
    while (in >> token) {
        if (!token.empty() && token[0] == '#') {
            std::string rest;
            std::getline(in, rest);
        } else {
            return true;
        }
    }
    return false;
}

bool loadPPM(const std::string& path, Image& img) {
    std::ifstream in(path);
    if (!in.is_open()) return false;

    std::string magic, tok;
    if (!skipCommentsAndWhitespace(in, magic) || magic != "P3") return false;
    if (!skipCommentsAndWhitespace(in, tok)) return false;
    img.width = std::stoi(tok);
    if (!skipCommentsAndWhitespace(in, tok)) return false;
    img.height = std::stoi(tok);
    if (!skipCommentsAndWhitespace(in, tok)) return false;
    img.maxval = std::stoi(tok);

    if (img.width <= 0 || img.height <= 0 || img.maxval <= 0) return false;
    img.pixels.resize(static_cast<size_t>(img.width) * img.height);

    for (auto& px : img.pixels) {
        if (!skipCommentsAndWhitespace(in, tok)) return false;
        px.r = clampInt(std::stoi(tok), 0, img.maxval);
        if (!skipCommentsAndWhitespace(in, tok)) return false;
        px.g = clampInt(std::stoi(tok), 0, img.maxval);
        if (!skipCommentsAndWhitespace(in, tok)) return false;
        px.b = clampInt(std::stoi(tok), 0, img.maxval);
    }
    return true;
}

bool savePPM(const std::string& path, const Image& img) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) return false;
    out << "P3\n" << img.width << " " << img.height << "\n" << img.maxval << "\n";
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            const auto& px = img.pixels[static_cast<size_t>(y) * img.width + x];
            out << px.r << " " << px.g << " " << px.b << (x + 1 == img.width ? "\n" : "  ");
        }
    }
    return true;
}

void toGrayscale(Image& img) {
    for (auto& px : img.pixels) {
        int y = static_cast<int>(std::lround(0.299 * px.r + 0.587 * px.g + 0.114 * px.b));
        y = clampInt(y, 0, img.maxval);
        px = {y, y, y};
    }
}

void invertColors(Image& img) {
    for (auto& px : img.pixels) {
        px.r = clampInt(img.maxval - px.r, 0, img.maxval);
        px.g = clampInt(img.maxval - px.g, 0, img.maxval);
        px.b = clampInt(img.maxval - px.b, 0, img.maxval);
    }
}

void adjustBrightness(Image& img, int delta) {
    for (auto& px : img.pixels) {
        px.r = clampInt(px.r + delta, 0, img.maxval);
        px.g = clampInt(px.g + delta, 0, img.maxval);
        px.b = clampInt(px.b + delta, 0, img.maxval);
    }
}

void adjustContrast(Image& img, double factor) {
    double mid = img.maxval / 2.0;
    for (auto& px : img.pixels) {
        px.r = clampInt(static_cast<int>(std::lround(mid + factor * (px.r - mid))), 0, img.maxval);
        px.g = clampInt(static_cast<int>(std::lround(mid + factor * (px.g - mid))), 0, img.maxval);
        px.b = clampInt(static_cast<int>(std::lround(mid + factor * (px.b - mid))), 0, img.maxval);
    }
}

void boxBlur(Image& img) {
    Image copy = img;
    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            long sum_r = 0, sum_g = 0, sum_b = 0;
            int count = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < img.width && ny >= 0 && ny < img.height) {
                        const auto& p = copy.pixels[static_cast<size_t>(ny) * img.width + nx];
                        sum_r += p.r; sum_g += p.g; sum_b += p.b;
                        ++count;
                    }
                }
            }
            img.pixels[static_cast<size_t>(y) * img.width + x] = {
                static_cast<int>(sum_r / count),
                static_cast<int>(sum_g / count),
                static_cast<int>(sum_b / count)
            };
        }
    }
}

bool cropImage(Image& img, int x0, int y0, int cw, int ch) {
    if (x0 < 0 || y0 < 0 || cw <= 0 || ch <= 0 || x0 + cw > img.width || y0 + ch > img.height) {
        return false;
    }
    std::vector<RGB> cropped(static_cast<size_t>(cw) * ch);
    for (int y = 0; y < ch; ++y) {
        for (int x = 0; x < cw; ++x) {
            cropped[static_cast<size_t>(y) * cw + x] =
                img.pixels[static_cast<size_t>(y0 + y) * img.width + (x0 + x)];
        }
    }
    img.width = cw;
    img.height = ch;
    img.pixels = std::move(cropped);
    return true;
}

bool resizeNearest(Image& img, int nw, int nh) {
    if (nw <= 0 || nh <= 0) return false;
    std::vector<RGB> resized(static_cast<size_t>(nw) * nh);
    for (int y = 0; y < nh; ++y) {
        int sy = std::min(img.height - 1, (y * img.height) / nh);
        for (int x = 0; x < nw; ++x) {
            int sx = std::min(img.width - 1, (x * img.width) / nw);
            resized[static_cast<size_t>(y) * nw + x] =
                img.pixels[static_cast<size_t>(sy) * img.width + sx];
        }
    }
    img.width = nw;
    img.height = nh;
    img.pixels = std::move(resized);
    return true;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int v;
        if (std::cin >> v) return v;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a valid integer.\n";
    }
}

int main() {
    std::string in_path, out_path;
    std::cout << "Input PPM (P3) path: ";
    std::cin >> in_path;
    Image img;
    if (!loadPPM(in_path, img)) {
        std::cerr << "Failed to load valid P3 PPM image.\n";
        return 1;
    }

    while (true) {
        std::cout << "\n1. Grayscale\n2. Invert\n3. Brightness\n4. Contrast\n"
                  << "5. Box Blur (3x3)\n6. Crop\n7. Resize (Nearest)\n8. Save & Exit\n";
        int op = readInt("Choice: ");
        if (op == 1) { toGrayscale(img); std::cout << "Applied grayscale.\n"; }
        else if (op == 2) { invertColors(img); std::cout << "Applied invert.\n"; }
        else if (op == 3) { adjustBrightness(img, readInt("Delta (-255..255): ")); }
        else if (op == 4) {
            double f;
            std::cout << "Contrast factor (e.g. 1.3): ";
            if (std::cin >> f) adjustContrast(img, f);
        } else if (op == 5) { boxBlur(img); std::cout << "Applied 3x3 box blur.\n"; }
        else if (op == 6) {
            int x = readInt("x0: "), y = readInt("y0: "), w = readInt("width: "), h = readInt("height: ");
            if (!cropImage(img, x, y, w, h)) std::cout << "Invalid crop bounds.\n";
        } else if (op == 7) {
            int w = readInt("New width: "), h = readInt("New height: ");
            if (!resizeNearest(img, w, h)) std::cout << "Invalid dimensions.\n";
        } else if (op == 8) {
            std::cout << "Output PPM path: ";
            std::cin >> out_path;
            if (savePPM(out_path, img)) std::cout << "Saved to " << out_path << "\n";
            else std::cerr << "Failed to save output.\n";
            break;
        }
    }
    return 0;
}