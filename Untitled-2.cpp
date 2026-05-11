#include <iostream>
#include <string>
#include <map>
#include <limits>
using namespace std;

// ─── Global State (mirrors JS variables) ───────────────────────────────────
string selectedColor     = "";
bool   designUploaded    = false;
string uploadedDesignUrl = "";
string selectedSize      = "";
string selectedGsm       = "";

// ─── Price Logic ────────────────────────────────────────────────────────────
int getCurrentPrice() {
    if (selectedGsm.find("210") != string::npos) return 699;
    if (selectedGsm.find("230") != string::npos) return 799;
    if (selectedGsm.find("250") != string::npos) return 899;
    return 699;
}

// ─── Readiness Check ────────────────────────────────────────────────────────
bool checkReady() {
    return designUploaded && !selectedColor.empty()
                          && !selectedSize.empty()
                          && !selectedGsm.empty();
}

// ─── Display Current State ──────────────────────────────────────────────────
void showStatus() {
    cout << "\n╔══════════════════════════════════════════╗\n";
    cout << "║        T-SHIRT CUSTOMIZER STATUS         ║\n";
    cout << "╠══════════════════════════════════════════╣\n";
    cout << "║  Color  : " << (selectedColor.empty()  ? "Not selected" : selectedColor)  << "\n";
    cout << "║  Size   : " << (selectedSize.empty()   ? "Not selected" : selectedSize)   << "\n";
    cout << "║  GSM    : " << (selectedGsm.empty()    ? "Not selected" : selectedGsm)    << "\n";
    cout << "║  Design : " << (designUploaded ? "Uploaded ✔️" : "Not uploaded")           << "\n";
    if (designUploaded)
        cout << "║  URL    : " << uploadedDesignUrl << "\n";
    cout << "║  Price  : ₹" << getCurrentPrice() << "\n";
    cout << "╠══════════════════════════════════════════╣\n";
    cout << "║  Add to Cart: " << (checkReady() ? "✔️ ENABLED" : "✘ DISABLED (fill all fields)") << "\n";
    cout << "╚══════════════════════════════════════════╝\n\n";
}

// ─── Color Selection ────────────────────────────────────────────────────────
void selectColor() {
    struct ColorInfo { string name; string mockup; };
    map<int, ColorInfo> colors = {
        {1, {"Black",  "front: black_front.png  | back: black_back.png"}},
        {2, {"Red",    "front: red_front.png    | back: red_back.png"}},
        {3, {"Purple", "front: purple_front.png | back: purple_back.png"}}
    };

    cout << "\n── Select Color ──\n";
    for (auto& c : colors)
        cout << "  [" << c.first << "] " << c.second.name << "\n";
    cout << "Choice: ";

    int ch; cin >> ch;
    if (colors.count(ch)) {
        selectedColor = colors[ch].name;
        cout << "✔️ Mockup loaded → " << colors[ch].mockup << "\n";
    } else {
        cout << "✘ Invalid choice.\n";
    }
}

// ─── Size Selection ─────────────────────────────────────────────────────────
void selectSize() {
    string sizes[] = {"S", "M", "L", "XL", "XXL"};
    cout << "\n── Select Size ──\n";
    for (int i = 0; i < 5; i++)
        cout << "  [" << i+1 << "] " << sizes[i] << "\n";
    cout << "Choice: ";

    int ch; cin >> ch;
    if (ch >= 1 && ch <= 5) {
        selectedSize = sizes[ch - 1];
        cout << "✔️ Size set to " << selectedSize << "\n";
    } else {
        cout << "✘ Invalid choice.\n";
    }
}

// ─── GSM Selection ──────────────────────────────────────────────────────────
void selectGsm() {
    string gsms[] = {"210 GSM", "230 GSM", "250 GSM"};
    int    prices[]= {699, 799, 899};
    cout << "\n── Select GSM ──\n";
    for (int i = 0; i < 3; i++)
        cout << "  [" << i+1 << "] " << gsms[i] << "  →  ₹" << prices[i] << "\n";
    cout << "Choice: ";

    int ch; cin >> ch;
    if (ch >= 1 && ch <= 3) {
        selectedGsm = gsms[ch - 1];
        cout << "✔️ GSM set to " << selectedGsm
             << "  |  Price updated to ₹" << getCurrentPrice() << "\n";
    } else {
        cout << "✘ Invalid choice.\n";
    }
}

// ─── Design Upload (simulated) ──────────────────────────────────────────────
void uploadDesign() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n── Upload Design ──\n";
    cout << "Enter design filename (e.g. my_design.png): ";
    string filename;
    getline(cin, filename);

    if (!filename.empty()) {
        uploadedDesignUrl = "https://static.wixstatic.com/media/" + filename;
        designUploaded    = true;
        cout << "✔️ Design uploaded!\n";
        cout << "  Preview URL: " << uploadedDesignUrl << "\n";
    } else {
        cout << "✘ No file entered.\n";
    }
}

// ─── View Mockup ────────────────────────────────────────────────────────────
void viewMockup() {
    cout << "\n── Mockup Viewer ──\n";
    if (selectedColor.empty()) {
        cout << "✘ Select a color first to see the mockup.\n";
        return;
    }
    cout << "  [Front View] → " << selectedColor << " T-Shirt Front\n";
    cout << "  [Back  View] → " << selectedColor << " T-Shirt Back\n";
    if (designUploaded)
        cout << "  [Design overlay active on both views]\n";
}

// ─── Add to Cart / Proceed ──────────────────────────────────────────────────
void addToCart() {
    if (!checkReady()) {
        cout << "\n✘ Cannot proceed. Please complete:\n";
        if (!designUploaded)    cout << "   → Upload a design\n";
        if (selectedColor.empty()) cout << "   → Select a color\n";
        if (selectedSize.empty())  cout << "   → Select a size\n";
        if (selectedGsm.empty())   cout << "   → Select a GSM\n";
        return;
    }

    int price = getCurrentPrice();
    string url = "/product-page/customize-your-vibe"
                 "?color="  + selectedColor +
                 "&size="   + selectedSize  +
                 "&gsm="    + selectedGsm   +
                 "&price="  + to_string(price) +
                 "&design=" + uploadedDesignUrl;

    cout << "\n╔══════════════════════════════════════════╗\n";
    cout << "║          PROCEEDING TO CHECKOUT          ║\n";
    cout << "╠══════════════════════════════════════════╣\n";
    cout << "║  Color  : " << selectedColor << "\n";
    cout << "║  Size   : " << selectedSize  << "\n";
    cout << "║  GSM    : " << selectedGsm   << "\n";
    cout << "║  Price  : ₹" << price        << "\n";
    cout << "║  Design : " << uploadedDesignUrl << "\n";
    cout << "╠══════════════════════════════════════════╣\n";
    cout << "║  Redirect URL:\n║  " << url << "\n";
    cout << "╚══════════════════════════════════════════╝\n";
    cout << "\n✔️ Order placed successfully!\n";
}

// ─── Main Menu ───────────────────────────────────────────────────────────────
int main() {
    cout << "╔══════════════════════════════════════════╗\n";
    cout << "║    CUSTOMIZE YOUR VIBE - T-SHIRT SHOP   ║\n";
    cout << "╚══════════════════════════════════════════╝\n";

    int choice = 0;
    while (choice != 7) {
        showStatus();
        cout << "── Main Menu ──\n";
        cout << "  [1] Select Color\n";
        cout << "  [2] Select Size\n";
        cout << "  [3] Select GSM\n";
        cout << "  [4] Upload Design\n";
        cout << "  [5] View Mockup\n";
        cout << "  [6] Add to Cart / Proceed\n";
        cout << "  [7] Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: selectColor();  break;
            case 2: selectSize();   break;
            case 3: selectGsm();    break;
            case 4: uploadDesign(); break;
            case 5: viewMockup();   break;
            case 6: addToCart();    break;
            case 7: cout << "\nGoodbye!\n"; break;
            default: cout << "✘ Invalid option.\n";
        }
    }
    return 0;
}