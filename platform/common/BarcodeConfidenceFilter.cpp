// BarcodeConfidenceFilter.cpp
#include "BarcodeConfidenceFilter.h"
#include <algorithm>
#include <unordered_set>

BarcodeConfidenceFilter::BarcodeConfidenceFilter(const Params& params)
    : params_(params),
      window_(params.rolling_window_size)
{}

void RollingBarcodeWindow::push(const DetectedInFrame& frame) {
    // Deduplicate frame first
    DetectedInFrame normalized;
    std::unordered_set<BarcodeKey> seen;

    for (const auto& barcode : frame) {
        if (seen.insert(barcode.value).second) {
            normalized.push_back(barcode);
        }
    }

    // Store normalized frame
    frames.push_back(normalized);

    // Increment frequency using normalized frame
    for (const auto& barcode : normalized) {
        frequency[barcode.value]++;
    }

    // Evict if needed
    if (frames.size() > max_frames) {
        const DetectedInFrame& old = frames.front();

        for (const auto& barcode : old) {
            auto it = frequency.find(barcode.value);
            if (it == frequency.end()) continue;

            if (--it->second == 0) {
                frequency.erase(it);
            }
        }

        frames.pop_front();
    }
}

void RollingBarcodeWindow::clear() {
    // implicit use of this; this->frames, this->frequency
    frames.clear(); // .clear() function used on deque and unordered map, from standard lib
    frequency.clear();
}

void BarcodeConfidenceFilter::push_frame(const std::vector<Barcode>& detected) {
    window_.push(detected);

    if (active_barcode_) {
        bool still_seen = std::any_of(
            detected.begin(),
            detected.end(),
            [&](const Barcode& b) {
                return b.value == *active_barcode_;
            }
        );

        if (still_seen) {
            missing_active_frames_ = 0;
        } else {
            ++missing_active_frames_;

            if (missing_active_frames_ >= params_.lost_threshold) {
                active_barcode_.reset();
                emitted_ = false;
                missing_active_frames_ = 0;
            }
        }
    }
}

std::optional<BarcodeKey> BarcodeConfidenceFilter::select_dominant_barcode() const {
    if (window_.frames.empty()) {
        return std::nullopt;
    }
    const int threshold = params_.dominance_threshold;
    if (threshold <= 0) {
        return std::nullopt;
    }
    std::optional<BarcodeKey> best_key;
    int best_count = 0;
    for (const auto& [key, count] : window_.frequency) {
        if (count > best_count) {
            best_count = count;
            best_key = key;
        }
    }
    if (!best_key || best_count < threshold) {
        return std::nullopt;
    }
    return best_key;
}

std::optional<Barcode> BarcodeConfidenceFilter::poll_emit() {
    auto dominant = select_dominant_barcode();
    if (!dominant) {
        return std::nullopt;
    }
    if (!active_barcode_ ||  *active_barcode_ != *dominant) {
        active_barcode_ = *dominant;
        emitted_ = false;
        missing_active_frames_ = 0;
    }
    if (!emitted_) {
        emitted_ = true;
        for (auto frame_it = window_.frames.rbegin(); frame_it != window_.frames.rend(); ++frame_it) {
            for (const auto& barcode : *frame_it) {
                if (barcode.value  == *dominant) {
                    return barcode;
                }
            }
        }
    }
    return std::nullopt;
}

void BarcodeConfidenceFilter::reset() {
    window_.clear();
    active_barcode_.reset();
    missing_active_frames_ = 0;
    emitted_ = false;
}