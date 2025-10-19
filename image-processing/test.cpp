#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

// Define the Pixel structure
struct Pixel {
    int red;
    int green;
    int blue;
};

// Define the Picture class
class Picture {
private:
    vector<Pixel> pixels;
    int width;
    int height;
    int maxIntensity;

public:
    // Constructor
    Picture() : width(0), height(0), maxIntensity(0) {}

    // Accessor for reading pixel
    const Pixel& get_pixel(int row, int col) const {
        int index = row * width + col;
        return pixels[index];
    }

    // Mutator for reading pixel
    Pixel& get_pixel(int row, int col) {
        int index = row * width + col;
        return pixels[index];
    }

    // Mutator for setting pixel
    void set_pixel(int row, int col, const Pixel& pixel) {
        get_pixel(row, col) = pixel;
    }

    // Mutator for inverting pixels
    void invert() {
        for (Pixel& pixel : pixels) {
            pixel.red = maxIntensity - pixel.red;
            pixel.green = maxIntensity - pixel.green;
            pixel.blue = maxIntensity - pixel.blue;
        }
    }

    // Mutator for flipping around the X axis
    void flip_x() {
        int topRow = 0;
        int bottomRow = height - 1;

        while (topRow < bottomRow) {
            for (int col = 0; col < width; ++col) {
                swap(get_pixel(topRow, col), get_pixel(bottomRow, col));
            }
            ++topRow;
            --bottomRow;
        }
    }

    // Mutator for flipping around the Y axis
    void flip_y() {
        int leftCol = 0;
        int rightCol = width - 1;

        while (leftCol < rightCol) {
            for (int row = 0; row < height; ++row) {
                swap(get_pixel(row, leftCol), get_pixel(row, rightCol));
            }
            ++leftCol;
            --rightCol;
        }
    }

    // Mutator for reading input PPM file
    bool read_input(istream& input) {
        string magicNumber;
        input >> magicNumber;

        if (magicNumber != "P3") {
            cerr << "Error: Invalid PPM file format. Expected P3." << endl;
            return false;
        }

        input >> width >> height >> maxIntensity;

        pixels.resize(width * height);

        for (int i = 0; i < width * height; ++i) {
            int r, g, b;
            input >> r >> g >> b;

            if (r > maxIntensity || g > maxIntensity || b > maxIntensity) {
                cerr << "Warning: Pixel value exceeds maximum intensity. Setting to max intensity." << endl;
                r = g = b = maxIntensity;
            }

            pixels[i] = {r, g, b};
        }

        return true;
    }

    // Accessor for writing output PPM file
    void write_output(ostream& output) const {
        output << "P3\n";
        output << width << " " << height << "\n";
        output << maxIntensity << "\n";

        for (const Pixel& pixel : pixels) {
            output << pixel.red << " " << pixel.green << " " << pixel.blue << "\n";
        }
    }
};

int main(int argc, char** argv) {
    if (argc != 4) {
        cerr << "Usage: " << "./ppm" << " <input_file> <output_file> [x|X|y|Y|i|I]" << endl;
        return 1;
    }

    // Open input file
    ifstream input(argv[1]);
    if (!input.is_open()) {
        cerr << "Unable to open input " << argv[1] << "." << endl;
        return 1;
    }

    // Open output file
    ofstream output(argv[2]);
    if (!output.is_open()) {
        cerr << "Error: Unable to open output file." << endl;
        return 1;
    }

    // Create Picture object
    Picture picture;

    // Read input file
    if (!picture.read_input(input)) {
        return 1;
    }

    // Process optional operations based on command line argument
    if (argv[3] != nullptr) {
        string operation = argv[3];
        if (operation == "I") {
            picture.invert();
        } else if (operation == "Y") {
            picture.flip_y();
        } else if (operation == "X") {
            picture.flip_x();
        } else {
            cerr << "Error: Invalid operation specified. Use [I|Y|X]." << endl;
            return 1;
        }
    }

    // Write output file
    picture.write_output(output);

    // Close files
    input.close();
    output.close();

    return 0;
}

