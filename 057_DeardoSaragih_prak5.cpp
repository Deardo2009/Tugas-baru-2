#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

// ============================================================
// STRUCT
// ============================================================

struct Movie {
    string nama;
    vector<string> genres;

    int jumlahEpisode;
    int jumlahSeason;

    string studio;

    float totalRatingValue;
    int totalUserRate;
    float rating;

    vector<Movie*> relatedMovies;

    Movie* left;
    Movie* right;

    Movie(string n, vector<string> g, int ep, int se, string st) {
        nama = n;
        genres = g;

        jumlahEpisode = ep;
        jumlahSeason  = se;

        studio = st;

        totalRatingValue = 0;
        totalUserRate    = 0;
        rating           = 0;

        left  = NULL;
        right = NULL;
    }
};

struct GenreNode {
    string nama;
    vector<Movie*> movies;
};

// ============================================================
// GLOBALS
// ============================================================

Movie* root = NULL;

unordered_map<string, GenreNode*> genreTable;

bool isAdmin = false;

// FIX #4: hapus Fiction & Comedy, sesuai soal
vector<string> validGenres = {
    "Action",
    "Animated",
    "Documentary",
    "Drama",
    "History",
    "Horror",
    "Musical",
    "Mystery",
    "War"
};

// ============================================================
// HELPERS
// ============================================================

string lowerCase(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}

vector<string> split(string s, char delimiter) {
    vector<string> result;
    string temp = "";

    for (char c : s) {
        if (c == delimiter) {
            while (temp.size() > 0 && temp[0]   == ' ') temp.erase(temp.begin());
            while (temp.size() > 0 && temp.back()== ' ') temp.pop_back();
            if (!temp.empty()) result.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }

    while (temp.size() > 0 && temp[0]   == ' ') temp.erase(temp.begin());
    while (temp.size() > 0 && temp.back()== ' ') temp.pop_back();
    if (!temp.empty()) result.push_back(temp);

    return result;
}

// FIX #6: normalisasi kapitalisasi, return nama genre yg benar atau ""
string normalizeGenre(string genre) {
    for (string& vg : validGenres) {
        if (lowerCase(vg) == lowerCase(genre)) return vg;
    }
    return "";
}

bool validGenre(string genre) {
    return normalizeGenre(genre) != "";
}

// ============================================================
// BST
// ============================================================

Movie* searchMovie(Movie* node, string nama) {
    if (node == NULL) return NULL;
    if (lowerCase(node->nama) == lowerCase(nama)) return node;
    if (lowerCase(nama) < lowerCase(node->nama))
        return searchMovie(node->left, nama);
    return searchMovie(node->right, nama);
}

Movie* insertMovie(Movie* node, Movie* movie) {
    if (node == NULL) return movie;
    if (lowerCase(movie->nama) < lowerCase(node->nama))
        node->left = insertMovie(node->left, movie);
    else
        node->right = insertMovie(node->right, movie);
    return node;
}

void inorder(Movie* node, vector<Movie*>& movies) {
    if (node == NULL) return;
    inorder(node->left, movies);
    movies.push_back(node);
    inorder(node->right, movies);
}

// ============================================================
// GENRE HASH TABLE
// ============================================================

void initializeGenreTable() {
    for (string g : validGenres) {
        GenreNode* genre = new GenreNode();
        genre->nama = g;
        genreTable[g] = genre;
    }
    // FIX #3: sort sekali saja di sini
    sort(validGenres.begin(), validGenres.end());
}

void addMovieToGenre(Movie* movie) {
    for (string g : movie->genres) {
        if (genreTable.count(g)) {
            genreTable[g]->movies.push_back(movie);
        }
    }
}

void addRelated(Movie* movie, Movie* related) {
    if (movie == NULL || related == NULL) return;
    if (movie->relatedMovies.size() >= 73)   return;

    // cek duplikat
    for (Movie* r : movie->relatedMovies)
        if (r == related) return;

    movie->relatedMovies.push_back(related);
}

// ============================================================
// DISPLAY & RATING
// ============================================================

void printMovie(Movie* movie) {
    cout << "\n---- " << movie->nama << " ----\n";

    cout << "Genre: ";
    for (int i = 0; i < (int)movie->genres.size(); i++) {
        cout << movie->genres[i];
        if (i != (int)movie->genres.size() - 1) cout << ", ";
    }
    cout << "\n";

    if (movie->jumlahEpisode == 0 && movie->jumlahSeason == 0) {
        cout << "Jumlah ep: -\n";
        cout << "Jumlah season: -\n";
    } else {
        cout << "Jumlah ep: "     << movie->jumlahEpisode << "\n";
        cout << "Jumlah season: " << movie->jumlahSeason  << "\n";
    }

    cout << "Film terkait:\n";
    if (movie->relatedMovies.empty()) {
        cout << "-\n";
    } else {
        for (Movie* rel : movie->relatedMovies)
            cout << "- " << rel->nama << "\n";
    }

    cout << "Studio: " << movie->studio << "\n";
    cout << fixed << setprecision(1);
    cout << "Rating: " << movie->rating << "\n";
}

void rateMovie(Movie* movie) {
    float userRate;

    cout << "\n==== Rate " << movie->nama << " ====\n";
    cout << "Rating (1-10): ";
    cin  >> userRate;
    cin.ignore();

    if (userRate < 1 || userRate > 10) {
        cout << "Rating harus antara 1 - 10\n";
        return;
    }

    movie->totalRatingValue += userRate;
    movie->totalUserRate++;
    movie->rating = movie->totalRatingValue / movie->totalUserRate;

    cout << fixed << setprecision(1);
    cout << "Rating terbaru: " << movie->rating << "\n";
}

// ============================================================
// MENU: SEMUA FILM
// ============================================================

void showAllFilm() {
    vector<Movie*> movies;
    inorder(root, movies);

    // FIX #5: loop agar bisa rate berkali-kali
    while (true) {
        cout << "\n==== Semua Film ====\n";

        vector<Movie*> films;
        for (Movie* m : movies)
            if (m->jumlahEpisode == 0 && m->jumlahSeason == 0) films.push_back(m);

        if (films.empty()) {
            cout << "Belum ada film.\n";
            return;
        }

        for (int i = 0; i < (int)films.size(); i++) {
            cout << fixed << setprecision(1);
            cout << i + 1 << ". " << films[i]->nama
                 << " | " << films[i]->rating << "\n";
        }

        cout << "\n[R]ate  [C]lose\n> ";

        char pilih;
        cin >> pilih;
        cin.ignore();
        pilih = tolower(pilih);

        if (pilih == 'c') break;

        if (pilih == 'r') {
            cout << "Pilih nomor film: ";
            int no;
            cin >> no;
            cin.ignore();
            if (no < 1 || no > (int)films.size()) {
                cout << "Nomor tidak valid\n";
                continue;
            }
            rateMovie(films[no - 1]);
        }
    }
}

// ============================================================
// MENU: SEMUA SERIES
// ============================================================

void showAllSeries() {
    vector<Movie*> movies;
    inorder(root, movies);

    while (true) {
        cout << "\n==== Semua Series ====\n";

        vector<Movie*> series;
        for (Movie* m : movies)
            if (m->jumlahEpisode > 0 || m->jumlahSeason > 0) series.push_back(m);

        if (series.empty()) {
            cout << "Belum ada series.\n";
            return;
        }

        for (int i = 0; i < (int)series.size(); i++) {
            cout << fixed << setprecision(1);
            cout << i + 1 << ". " << series[i]->nama
                 << " | " << series[i]->rating << "\n";
        }

        cout << "\n[R]ate  [C]lose\n> ";

        char pilih;
        cin >> pilih;
        cin.ignore();
        pilih = tolower(pilih);

        if (pilih == 'c') break;

        if (pilih == 'r') {
            cout << "Pilih nomor series: ";
            int no;
            cin >> no;
            cin.ignore();
            if (no < 1 || no > (int)series.size()) {
                cout << "Nomor tidak valid\n";
                continue;
            }
            rateMovie(series[no - 1]);
        }
    }
}

// ============================================================
// MENU: SEARCH
// ============================================================

void searchFilmMenu() {
    string nama;
    cout << "\n==== Search Film / Series ====\n";
    cout << "Nama: ";
    getline(cin, nama);

    Movie* movie = searchMovie(root, nama);

    if (movie == NULL) {
        cout << "Film tidak ditemukan\n";
        return;
    }

    while (true) {
        printMovie(movie);
        cout << "\n[R]ate  [C]lose\n> ";

        char pilih;
        cin >> pilih;
        cin.ignore();
        pilih = tolower(pilih);

        if      (pilih == 'r') rateMovie(movie);
        else if (pilih == 'c') break;
    }
}

// ============================================================
// MENU: GENRE
// ============================================================

void genreMenu() {
    // FIX #3: tidak perlu sort lagi, sudah di-sort di initializeGenreTable()

    cout << "\n==== Pilih Genre ====\n";
    for (int i = 0; i < (int)validGenres.size(); i++)
        cout << i + 1 << ". " << validGenres[i] << "\n";
    cout << "0. Kembali\n";

    int pilih;
    cout << "Pilih: ";
    cin >> pilih;
    cin.ignore();

    if (pilih < 1 || pilih > (int)validGenres.size()) return;

    string genre = validGenres[pilih - 1];
    vector<Movie*>& movies = genreTable[genre]->movies;

    if (movies.empty()) {
        cout << "Tidak ada film di genre ini.\n";
        return;
    }

    int index = 0;

    while (true) {
        cout << "\n==== Genre " << genre << " ====\n";
        printMovie(movies[index]);

        cout << "\n[N]ext  [P]revious  [R]ate  [C]lose\n> ";

        char ch;
        cin >> ch;
        cin.ignore();
        ch = tolower(ch);

        if (ch == 'n') {
            index = (index + 1) % movies.size();
        } else if (ch == 'p') {
            index = ((index - 1) + (int)movies.size()) % movies.size();
        } else if (ch == 'r') {
            rateMovie(movies[index]);
        } else if (ch == 'c') {
            break;
        }
    }
}

// ============================================================
// MENU: TAMBAH FILM (admin)
// ============================================================

void tambahFilmMenu() {
    cout << "\n==== Tambah Film / Series ====\n";

    // Nama
    string nama;
    cout << "Nama: ";
    getline(cin, nama);

    if (searchMovie(root, nama) != NULL) {
        cout << nama << " sudah terdaftar\n";
        return;
    }

    // Genre — FIX #6: normalisasi kapitalisasi
    string genreInput;
    cout << "Genre (pisah ,): ";
    getline(cin, genreInput);

    vector<string> inputGenres = split(genreInput, ',');
    vector<string> finalGenres;

    for (string g : inputGenres) {
        string normalized = normalizeGenre(g);
        if (normalized.empty()) {
            cout << "Genre " << g << " tidak terdaftar\n";
        } else {
            finalGenres.push_back(normalized);
        }
    }

    if (finalGenres.empty()) {
        cout << "Semua genre tidak valid. Film tidak ditambahkan.\n";
        return;
    }

    // Episode & Season
    int ep, season;
    cout << "Jumlah Episode (0 jika film): ";
    cin >> ep;
    cout << "Jumlah Season  (0 jika film): ";
    cin >> season;
    cin.ignore();

    // Related
    string relatedInput;
    cout << "Film terkait (pisah , / kosongkan jika tidak ada): ";
    getline(cin, relatedInput);

    // Studio
    string studio;
    cout << "Studio: ";
    getline(cin, studio);

    // Insert ke BST
    Movie* movie = new Movie(nama, finalGenres, ep, season, studio);
    root = insertMovie(root, movie);
    addMovieToGenre(movie);

    // Hubungkan related (graph dua arah)
    if (!relatedInput.empty()) {
        vector<string> relatedNames = split(relatedInput, ',');
        for (string rel : relatedNames) {
            Movie* relatedMovie = searchMovie(root, rel);
            if (relatedMovie == NULL) {
                cout << "Film " << rel << " tidak ditemukan\n";
            } else {
                addRelated(movie, relatedMovie);
                addRelated(relatedMovie, movie);
            }
        }
    }

    cout << nama << " berhasil ditambahkan!\n";
}

// ============================================================
// ADMIN LOGIN
// ============================================================

void adminLogin() {
    string pass;
    cout << "\n==== Wordboxd Admin ====\n";
    cout << "Passphrase: ";
    getline(cin, pass);

    if (pass == "akuadmin727") {
        isAdmin = true;
        cout << "Berhasil login admin\n";
    } else {
        cout << "Passphrase salah\n";
    }
}

// ============================================================
// SAVE & LOAD — FIX #1 & #2
// ============================================================

void saveMovies(Movie* node, ofstream& file) {
    if (node == NULL) return;
    saveMovies(node->left, file);

    // FORMAT CSV: nama,ep,season,studio,totalRatingValue,totalUserRate,rating,"genre1|genre2","related1|related2"
    // genre & related pakai | sebagai pemisah internal (biar tidak bentrok dengan koma CSV)
    file << node->nama             << ","
         << node->jumlahEpisode    << ","
         << node->jumlahSeason     << ","
         << node->studio           << ","
         << node->totalRatingValue << ","
         << node->totalUserRate    << ","
         << node->rating           << ",";

    // genre — pisah pakai |
    for (int i = 0; i < (int)node->genres.size(); i++) {
        file << node->genres[i];
        if (i != (int)node->genres.size() - 1) file << "|";
    }
    file << ",";

    // related — pisah pakai |
    for (int i = 0; i < (int)node->relatedMovies.size(); i++) {
        file << node->relatedMovies[i]->nama;
        if (i != (int)node->relatedMovies.size() - 1) file << "|";
    }
    file << "\n";

    saveMovies(node->right, file);
}

struct RelatedEntry {
    string movieNama;
    vector<string> relatedNames;
};

void loadMovies() {
    ifstream file("movies.csv");
    if (!file.is_open()) return;

    vector<RelatedEntry> relatedQueue;

    string line;
    // skip header
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        // handle Windows line ending \r\n
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty()) continue;

        vector<string> parts = split(line, ',');
        if (parts.size() < 8) continue; // minimal 8 kolom (related boleh kosong)

        string nama             = parts[0];
        int    ep               = stoi(parts[1]);
        int    season           = stoi(parts[2]);
        string studio           = parts[3];
        float  totalRatingValue = stof(parts[4]);
        int    totalUserRate    = stoi(parts[5]);
        float  rating           = stof(parts[6]);
        string genreStr         = parts[7];
        string relatedStr       = (parts.size() >= 9) ? parts[8] : "";

        vector<string> genres;
        if (!genreStr.empty())
            genres = split(genreStr, '|');

        Movie* movie = new Movie(nama, genres, ep, season, studio);
        movie->totalRatingValue = totalRatingValue;
        movie->totalUserRate    = totalUserRate;
        movie->rating           = rating;

        root = insertMovie(root, movie);
        addMovieToGenre(movie);

        if (!relatedStr.empty()) {
            RelatedEntry entry;
            entry.movieNama    = nama;
            entry.relatedNames = split(relatedStr, '|');
            relatedQueue.push_back(entry);
        }
    }

    file.close();

    // Pass kedua: reconnect pointer related
    for (RelatedEntry& entry : relatedQueue) {
        Movie* movie = searchMovie(root, entry.movieNama);
        if (!movie) continue;
        for (string& relName : entry.relatedNames) {
            Movie* rel = searchMovie(root, relName);
            if (rel) addRelated(movie, rel);
        }
    }
}

void saveToFile() {
    ofstream file("movies.csv");
    if (!file.is_open()) {
        cout << "Gagal menyimpan data.\n";
        return;
    }
    // tulis header CSV
    file << "nama,jumlahEpisode,jumlahSeason,studio,totalRatingValue,totalUserRate,rating,genres,relatedMovies\n";
    saveMovies(root, file);
    file.close();
    cout << "Data berhasil disimpan ke movies.csv\n";
}

// ============================================================
// SEED DATA
// ============================================================

void seedData() {
    Movie* deadpool = new Movie("Deadpool", {"Action", "Drama"}, 0, 0, "Marvel");
    deadpool->rating = 9.2; deadpool->totalRatingValue = 92; deadpool->totalUserRate = 10;

    Movie* interstellar = new Movie("Interstellar", {"Drama", "Mystery"}, 0, 0, "Warner Bros");
    interstellar->rating = 9.1; interstellar->totalRatingValue = 91; interstellar->totalUserRate = 10;

    Movie* andor = new Movie("Andor", {"Action", "Drama"}, 24, 2, "Lucasfilm");
    andor->rating = 8.9; andor->totalRatingValue = 89; andor->totalUserRate = 10;

    root = insertMovie(root, deadpool);
    root = insertMovie(root, interstellar);
    root = insertMovie(root, andor);

    addMovieToGenre(deadpool);
    addMovieToGenre(interstellar);
    addMovieToGenre(andor);
}

// ============================================================
// MAIN
// ============================================================

int main() {
    initializeGenreTable();

    loadMovies();

    if (root == NULL) seedData();

    while (true) {
        cout << "\n==== Wordboxd";
        if (isAdmin) cout << " [ADMIN]";
        cout << " ====\n";

        cout << "1. Genre\n";
        cout << "2. Search Film / Series\n";
        cout << "3. Semua Film\n";
        cout << "4. Semua Series\n";

        if (isAdmin) cout << "5. Tambah Film / Series\n";

        // FIX #7: opsi keluar
        cout << "6. Simpan & Keluar\n";
        cout << "0. Admin Login\n";
        cout << "Pilihan: ";

        int pilih;
        cin >> pilih;
        cin.ignore(); // bersihkan newline sekali di sini, konsisten

        switch (pilih) {
            case 0: adminLogin();     break;
            case 1: genreMenu();      break;
            case 2: searchFilmMenu(); break;
            case 3: showAllFilm();    break;
            case 4: showAllSeries();  break;
            case 5:
                if (isAdmin) tambahFilmMenu();
                else cout << "Akses ditolak. Login sebagai admin dulu.\n";
                break;
            case 6:
                saveToFile();
                cout << "Sampai jumpa!\n";
                return 0;
            default:
                cout << "Pilihan tidak valid\n";
        }
    }

    return 0;
}
