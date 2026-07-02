// pipeline_tests.cpp

#include <common/BarcodePipeline.h>
#include <cassert>
#include <iostream>
#include <random>

static std::string generate_ean13_value() {
    std::string digits;
    digits.reserve(13);

    static std::mt19937 mt(std::random_device{}());
    static std::uniform_int_distribution<int> ud(0,9);

    int even_sum = 0;
    int odd_sum = 0;

    for (int i = 1; i <= 12; i++) {
        int d = ud(mt);

        if (i % 2 == 0)
            even_sum += d;
        else
            odd_sum += d;

        digits += '0' + d;
    }

    even_sum *= 3;
    int total = even_sum + odd_sum;
    int check = (10 - (total % 10)) % 10;

    digits += '0' + check;

    return digits;
}

static Barcode make_ean13(const std::string& value) {
    Barcode b;
    b.kind = BarcodeKind::Linear1D;
    b.format = BarcodeFormat::EAN13;
    b.value = value;
    return b;
}

static Barcode make_upc(const std::string& value) {
    Barcode b;
    b.kind = BarcodeKind::Linear1D;
    b.format = BarcodeFormat::UPC_A;
    b.value = value;
    return b;
}

static BarcodePipeline make_pipeline() {
    BarcodeConfidenceFilter::Params params;
    params.rolling_window_size = 5;
    params.dominance_threshold = 3;
    params.lost_threshold = 2;
    return BarcodePipeline(params);
}

void test_basic_emission() {

    auto pipeline = make_pipeline();

    Barcode b = make_ean13("4006381333931");

    assert(!pipeline.process({b}));
    assert(!pipeline.process({b}));

    auto emitted = pipeline.process({b});
    assert(emitted.has_value());
    assert(emitted->value == "4006381333931");

    assert(!pipeline.process({b}));

    std::cout << "basic_emission passed\n";
}

void test_reappearance() {

    auto pipeline = make_pipeline();
    Barcode b = make_ean13("4006381333931");

    pipeline.process({b});
    pipeline.process({b});
    pipeline.process({b});   // first emission

    pipeline.process({});
    pipeline.process({});    // lost threshold reached

    // flush remaining window memory
    pipeline.process({});
    pipeline.process({});
    pipeline.process({});

    bool emitted = false;

    for (int i = 0; i < 5; i++) {
        auto out = pipeline.process({b});
        if (out) {
            emitted = true;
            break;
        }
    }

    assert(emitted);

    std::cout << "reappearance passed\n";
}

void test_invalid_barcode() {

    auto pipeline = make_pipeline();

    Barcode invalid = make_ean13("1234567890123");

    assert(!pipeline.process({invalid}));
    assert(!pipeline.process({invalid}));
    assert(!pipeline.process({invalid}));

    std::cout << "invalid_barcode passed\n";
}

void test_upc_normalization() {

    auto pipeline = make_pipeline();

    Barcode upc = make_upc("036000291452");

    assert(!pipeline.process({upc}));
    assert(!pipeline.process({upc}));

    auto emitted = pipeline.process({upc});

    assert(emitted.has_value());
    assert(emitted->value == "0036000291452");

    std::cout << "upc_normalization passed\n";
}

void test_duplicate_frame() {

    auto pipeline = make_pipeline();

    Barcode b = make_ean13("4006381333931");

    assert(!pipeline.process({b,b}));
    assert(!pipeline.process({b,b}));

    auto emitted = pipeline.process({b,b});
    assert(emitted.has_value());

    std::cout << "duplicate_frame passed\n";
}

void test_random_noise() {

    auto pipeline = make_pipeline();

    for(int i=0;i<100;i++) {
        Barcode b = make_ean13(generate_ean13_value());
        auto out = pipeline.process({b});

        assert(!out.has_value());
    }

    std::cout << "random_noise passed\n";
}

int main() {

    test_basic_emission();
    test_reappearance();
    test_invalid_barcode();
    test_upc_normalization();
    test_duplicate_frame();
    test_random_noise();
    std::cout << "\nAll pipeline tests passed\n";

    return 0;
}