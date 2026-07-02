// BarcodeConfidenceFilter.h
#include <calorie/Barcode.h>
#include <deque>
#include <unordered_map>
#include <vector>
#include <string>
#include <optional>

using BarcodeKey = std::string;
using DetectedInFrame = std::vector<Barcode>;

// RollingBarcodeWindow chronological, frames.front() is oldest frame in window, frames.back() is most recent
struct RollingBarcodeWindow {
    std::deque<DetectedInFrame> frames;
    std::unordered_map<BarcodeKey, int> frequency;
    size_t max_frames;

    explicit RollingBarcodeWindow(size_t max) 
        : max_frames(max) {}

    void push(const DetectedInFrame& frame);
    void clear();
};

class BarcodeConfidenceFilter {
public:
    struct Params {
        size_t rolling_window_size = 15;
        int dominance_threshold = 5;   // frames seen in window
        int lost_threshold = 10;        // consecutive missing frames
    };

    explicit BarcodeConfidenceFilter(const Params& params);

    // feed detected barcodes for the current frame
    void push_frame(const std::vector<Barcode>& detected);

    // returns a barcode only once per stable visual presence
    std::optional<Barcode> poll_emit();

    // hard reset (camera restart, level change, etc)
    void reset();

private:
    // config
    Params params_;

    // history
    RollingBarcodeWindow window_;

    // active tracking state
    std::optional<BarcodeKey> active_barcode_;
    int missing_active_frames_ = 0;
    bool emitted_ = false;

    // helpers
    std::optional<BarcodeKey> select_dominant_barcode() const;
};

