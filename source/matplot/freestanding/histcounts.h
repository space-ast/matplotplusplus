//
// Created by Alan Freitas on 10/08/20.
//

#ifndef MATPLOTPLUSPLUS_HISTCOUNTS_H
#define MATPLOTPLUSPLUS_HISTCOUNTS_H

#include <vector>

#include <matplot/axes_objects/histogram.h>

namespace matplot {
    /// Histogram count with custom binning and custom normalization
    /// \return Pair with <values per bin, edges>
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data,
               histogram::binning_algorithm binning_alg =
                   histogram::binning_algorithm::automatic,
               histogram::normalization_t normalization_alg =
                   histogram::normalization_t::count);

    /// Histogram count with automatic binning and custom normalization
    /// \return pair with <values,edges>
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data,
               histogram::normalization_t normalization_alg);

    /// Histogram count with fixed number of bins
    /// \return pair with <values,edges>
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data, size_t nbins,
               histogram::normalization_t normalization_alg =
                   histogram::normalization_t::count);

    /// Histogram count with fixed edges
    /// \return normalized values for each edge
    MATPLOT_EXPORTS
    std::vector<double>
    histcounts(const std::vector<double> &data,
               const std::vector<double> &edges,
               histogram::normalization_t normalization_alg =
                   histogram::normalization_t::count);

    /// Normalize the number of points in a bin
    MATPLOT_EXPORTS
    std::vector<std::vector<double>>
    histnormalize2(const std::vector<std::vector<size_t>> &bin_count,
                   const std::vector<double> &xbin_edges,
                   const std::vector<double> &ybin_edges, size_t data_size,
                   histogram::normalization_t normalization_algorithm);

    /// Count number of points in each bin defined by the 2 dimensional edges
    MATPLOT_EXPORTS
    std::vector<std::vector<double>> histcounts2(
        const std::vector<double> &x_data, const std::vector<double> &y_data,
        const std::vector<double> &x_edges, const std::vector<double> &y_edges,
        histogram::normalization_t normalization_algorithm =
            histogram::normalization_t::count);
} // namespace matplot

#endif // MATPLOTPLUSPLUS_HISTCOUNTS_H
