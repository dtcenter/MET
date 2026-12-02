.. _appendixC:

********************************
Appendix C Verification Measures
********************************

This appendix provides specific information about the many verification statistics and measures that are computed by MET. These measures are categorized into measures for categorical (dichotomous) variables; measures for continuous variables; measures for probabilistic forecasts and measures for neighborhood methods. While the continuous, categorical, and probabilistic statistics are computed by both the Point-Stat and Grid-Stat tools, the neighborhood verification measures are only provided by the Grid-Stat tool.


Which statistics are the same, but with different names?
========================================================

.. list-table:: Statistics in MET and other names they have been published under.
  :widths: auto
  :header-rows: 1

  * - Statistics in MET
    - Other names for the same statistic
  * - Probability of Detection
    - Hit Rate
  * - Probability of False Detection
    - False Alarm Rate (not Ratio)
  * - Critical Success Index
    - Threat Score
  * - Gilbert Skill Score
    - Equitable Threat Score
  * - Hanssen and Kuipers Discriminant
    - True Skill Statistic, Peirce's Skill Score
  * - Heidke Skill Score
    - Cohen's K
  * - Odds Ratio Skill Score
    - Yule's Q
  * - Mean Error
    - Magnitude Bias
  * - Mean Error Squared (ME2)
    - MSE by Mean Difference
  * - Bias Corrected MSE
    - MSE by Pattern Variation
  * - MSESS
    - Murphy's MSESS
  * - Pearson Correlation
    - Anomalous Pattern Correlation
  * - Anomaly Correlation
    - Anomalous Correction
  * - Rank Histogram
    - Talagrand Diagram
  * - Reliability Diagram
    - Attributes Diagram
  * - Ignorance Score
    - Logarithmic Scoring Rule


.. _categorical variables:

MET Verification Measures for Categorical (Dichotomous) Variables
=================================================================


The verification statistics for dichotomous variables are formulated using a contingency table such as the one shown in :numref:`table_2X2`. In this table f represents the forecasts and o represents the observations; the two possible forecast and observation values are represented by the values 0 and 1. The values in :numref:`table_2X2` are counts of the number of occurrences of the four possible combinations of forecasts and observations.

.. _table_2X2:

.. list-table:: 2x2 contingency table in terms of counts. The :math:`\mathbf{n}_\mathbf{ij}` values in the table represent the counts in each forecast-observation category, where :math:`\mathbf{i}` represents the forecast and :math:`\mathbf{j}` represents the observations. The "." symbols in the total cells represent sums across categories.
  :widths: auto
  :header-rows: 2

  * - Forecast
    - Observation
    -
    - Total
  * -
    - o = 1 (e.g., "Yes")
    - o = 0 (e.g., "No")
    -
  * - f = 1 (e.g., "Yes")
    - :math:`\mathbf{n}_{11}`
    - :math:`\mathbf{n}_{10}`
    - :math:`\mathbf{n}_{1.} = \mathbf{n}_{11} + \mathbf{n}_{10}`
  * - f = 0 (e.g., "No")
    - :math:`\mathbf{n}_{01}`
    - :math:`\mathbf{n}_{00}`
    - :math:`\mathbf{n}_{0.} = \mathbf{n}_{01} + \mathbf{n}_{00}`
  * - Total
    - :math:`\mathbf{n}_{.1} = \mathbf{n}_{11} + \mathbf{n}_{01}`
    - :math:`\mathbf{n}_{.0} = \mathbf{n}_{10} + \mathbf{n}_{00}`
    - :math:`T = \mathbf{n}_{11} + \mathbf{n}_{10} + \mathbf{n}_{01} + \mathbf{n}_{00}`


The counts, :math:`n_{11}, n_{10}, n_{01}, \text{and } n_{00},` are sometimes called the "Hits", "False alarms", "Misses", and "Correct rejections", respectively.

By dividing the counts in the cells by the overall total, T, the joint proportions, :math:`\mathbf{p}_{11}, \mathbf{p}_{10}, \mathbf{p}_{01}, \text{and } \mathbf{p}_{00}` can be computed. Note that :math:`\mathbf{p}_{11} + \mathbf{p}_{10} + \mathbf{p}_{01} + \mathbf{p}_{00} = 1.` Similarly, if the counts are divided by the row (column) totals, conditional proportions, based on the forecasts (observations) can be computed. All of these combinations and the basic counts can be produced by the Point-Stat tool.

The values in :numref:`table_2X2` can also be used to compute the F, O, and H relative frequencies that are produced by the NCEP Verification System, and the Point-Stat tool provides an option to produce the statistics in this form. In terms of the other statistics computed by the Point-Stat tool, F is equivalent to the Mean Forecast; H is equivalent to POD; and O is equivalent to the Base Rate. All of these statistics are defined in the subsections below. The Point-Stat tool also provides the total number of observations, **T**.

The categorical verification measures produced by the Point-Stat and Grid-Stat tools are described in the following subsections. They are presented in the order shown in :numref:`table_PS_format_info_FHO` through :numref:`table_PS_format_info_CTS`.

TOTAL
-----

The total number of forecast-observation pairs, **T**.

Base Rate
---------

Called "O_RATE" in FHO output :numref:`table_PS_format_info_FHO`

Called "BASER" in CTS output :numref:`table_PS_format_info_CTS`

The base rate is defined as :math:`\bar{o} = \frac{n_{11} + n_{01}}{T} = \frac{n_{.1}}{T}.` This value is also known as the sample climatology, and is the relative frequency of occurrence of the event (i.e., o = 1). The base rate is equivalent to the "O" value produced by the NCEP Verification System.

Mean Forecast
-------------

Called "F_RATE" in FHO output :numref:`table_PS_format_info_FHO`

Called "FMEAN" in CTS output :numref:`table_PS_format_info_CTS`

The mean forecast value is defined as :math:`\bar{f} = \frac{n_{11} + n_{10}}{T} = \frac{n_{1.}}{T}.`

This statistic is comparable to the base rate and is the relative frequency of occurrence of a forecast of the event (i.e., **f = 1**). The mean forecast is equivalent to the "F" value computed by the NCEP Verification System.

Accuracy
--------

Called "ACC" in CTS output :numref:`table_PS_format_info_CTS`

Accuracy for a 2x2 contingency table is defined as

.. math:: \text{ACC } = \frac{n_{11} + n_{00}}{T}.

That is, it is the proportion of forecasts that were either hits or correct rejections - the fraction that were correct. Accuracy ranges from 0 to 1; a perfect forecast would have an accuracy value of 1. Accuracy should be used with caution, especially for rare events, because it can be strongly influenced by large values of :math:`\mathbf{n_{00}}`.

Frequency Bias
--------------

Called "FBIAS" in CTS output :numref:`table_PS_format_info_CTS`

Frequency Bias is the ratio of the total number of forecasts of an event to the total number of observations of the event. It is defined as

.. math:: \text{Bias } = \frac{n_{11} + n_{10}}{n_{11} + n_{01}} = \frac{n_{1.}}{n_1}.

A "good" value of Frequency Bias is close to 1; a value greater than 1 indicates the event was forecasted too frequently and a value less than 1 indicates the event was not forecasted frequently enough.

H_RATE
------

Called "H_RATE" in FHO output :numref:`table_PS_format_info_FHO`

H_RATE is defined as

.. only:: latex

  .. math::  \text{H\_RATE } = \frac{n_{11}}{T}.

.. only:: html

  .. math::  \text{H_RATE } = \frac{n_{11}}{T}.

H_RATE is equivalent to the H value computed by the NCEP verification system. H_RATE ranges from 0 to 1; a perfect forecast would have H_RATE = 1.

Probability of Detection (POD)
------------------------------

Called "PODY" in CTS output :numref:`table_PS_format_info_CTS`

POD is defined as

.. math:: \text{POD } = \frac{n_{11}}{n_{11} + n_{01}} = \frac{n_{11}}{n_1}.


It is the fraction of events that were correctly forecasted to occur. POD is also known as the hit rate. POD ranges from 0 to 1; a perfect forecast would have POD = 1.

Probability of False Detection (POFD)
-------------------------------------

Called "POFD" in CTS output :numref:`table_PS_format_info_CTS`

POFD is defined as

.. math:: \text{POFD } = \frac{n_{10}}{n_{10} + n_{00}} = \frac{n_{10}}{n_{.0}}.


It is the proportion of non-events that were forecast to be events. POFD is also often called the False Alarm Rate. POFD ranges from 0 to 1; a perfect forecast would have POFD = 0.

Probability of Detection of the Non-Event (PODn)
------------------------------------------------

Called "PODN" in CTS output :numref:`table_PS_format_info_CTS`

PODn is defined as

.. math:: \text{PODN } = \frac{n_{00}}{n_{10} + n_{00}} = \frac{n_{00}}{n_{.0}}.

It is the proportion of non-events that were correctly forecasted to be non-events. Note that PODn = 1 - POFD. PODn ranges from 0 to 1. Like POD, a perfect forecast would have PODn = 1.

False Alarm Ratio (FAR)
-----------------------

Called "FAR" in CTS output :numref:`table_PS_format_info_CTS`

FAR is defined as

.. math:: \text{FAR } = \frac{n_{10}}{n_{10} + n_{11}} = \frac{n_{10}}{n_{1.}}.

It is the proportion of forecasts of the event occurring for which the event did not occur. FAR ranges from 0 to 1; a perfect forecast would have FAR = 0.

Critical Success Index (CSI)
----------------------------

Called "CSI" in CTS output :numref:`table_PS_format_info_CTS`

CSI is defined as

.. math:: \text{CSI } = \frac{n_{11}}{n_{11} + n_{10} + n_{01}}.

It is the ratio of the number of times the event was correctly forecasted to occur to the number of times it was either forecasted or occurred. CSI ignores the "correct rejections" category (i.e., :math:`\mathbf{n_{00}}`). CSI is also known as the Threat Score (TS). CSI can also be written as a nonlinear combination of POD and FAR, and is strongly related to Frequency Bias and the Base Rate.

Gilbert Skill Score (GSS)
-------------------------

Called "GSS" in CTS output :numref:`table_PS_format_info_CTS`

GSS is based on the CSI, corrected for the number of hits that would be expected by chance. In particular,

.. math:: \text{GSS } = \frac{n_{11} - C_1}{n_{11} + n_{10} + n_{01} - C_1},

where

.. math:: C = \frac{(n_{11} + n_{10}) (n_{11} + n_{01})}{T}.

GSS is also known as the Equitable Threat Score (ETS). GSS values range from -1/3 to 1. A no-skill forecast would have GSS = 0; a perfect forecast would have GSS = 1.

Hanssen-Kuipers Discriminant (HK)
----------------------------------

Called "HK" in CTS output :numref:`table_PS_format_info_CTS`

HK is defined as

.. math:: \text{HK } = \frac{n_{11} n_{00} - n_{10} n_{01}}{(n_{11} + n_{01}) (n_{10} + n_{00})}.

More simply, HK = POD :math:`-` POFD.

HK is also known as the True Skill Statistic (TSS) and less commonly (although perhaps more properly) as the Peirce Skill Score. HK measures the ability of the forecast to discriminate between (or correctly classify) events and non-events. HK values range between -1 and 1. A value of 0 indicates no skill; a perfect forecast would have HK = 1.

Heidke Skill Score (HSS)
------------------------

Called "HSS" in CTS output :numref:`table_PS_format_info_CTS` and "HSS" in MCTS output :numref:`table_PS_format_info_MCTS`

HSS is a skill score based on Accuracy, where the Accuracy is compared to the number of correct forecasts that would be expected by chance. In particular,

.. math:: \text{HSS } = \frac{n_{11} + n_{00} - C_2}{T - C_2},

where

.. math:: C_2 = \frac{(n_{11} + n_{10}) (n_{11} + n_{01}) + (n_{01} + n_{00}) (n_{10} + n_{00})}{T}.

Note that the C_2 value is calculated based on the data fields supplied by the user. Therefore, for C2 to appropriately represent a random forecast,
a sufficiently large sized dataset of forecasts and observations would be needed.

HSS can range from minus infinity to 1. A perfect forecast would have HSS = 1.

Heidke Skill Score - Expected Correct (HSS_EC)
----------------------------------------------

Called "HSS_EC" in CTS output :numref:`table_PS_format_info_CTS` and MCTS output :numref:`table_PS_format_info_MCTS`

HSS_EC calculates the HSS as described above, but with a C2 value based on a set expected chance (EC) value.
Instead of C2 being calculated by the user’s dataset,

.. math:: \text{HSS } = \text{T*EC },

where EC is allowed to be prescribed by the user ranging from 0 to 1. By default the EC is set to 1 divided by the number of contingency table categories,
e.g., EC is set to 0.33333 for a 3 category (tercile) forecast and 0.5 for a two category (binary) forecast.

HSS_EC can range from minus infinity to 1. A perfect forecast would have HSS_EC = 1.

Odds Ratio (OR)
---------------

Called "ODDS" in CTS output :numref:`table_PS_format_info_CTS`

OR measures the ratio of the odds of a forecast of the event being correct to the odds of a forecast of the event being wrong. OR is defined as

.. math:: \text{OR } = \frac{n_{11} \times n_{00}}{n_{10} \times n_{01}} = \frac{(\frac{\text{POD}}{1 - \text{POD}})}{(\frac{\text{POFD}}{1 - \text{POFD}})}.

OR can range from 0 to :math:`\infty`. A perfect forecast would have a value of OR = infinity. OR is often expressed as the log Odds Ratio or as the Odds Ratio Skill Score (:ref:`Stephenson, 2000 <Stephenson-2000>`).

Logarithm of the Odds Ratio (LODDS)
-----------------------------------

Called "LODDS" in CTS output :numref:`table_PS_format_info_CTS`

LODDS transforms the odds ratio via the logarithm, which tends to normalize the statistic for rare events (:ref:`Stephenson, 2000 <Stephenson-2000>`). However, it can take values of :math:`\pm\infty` when any of the contingency table counts is 0. LODDS is defined as :math:`\text{LODDS} = ln(OR)`.

Odds Ratio Skill Score (ORSS)
-----------------------------

Called "ORSS" in CTS output :numref:`table_PS_format_info_CTS`

ORSS is a skill score based on the odds ratio. ORSS is defined as

.. math:: \text{ORSS } = \frac{OR - 1}{OR + 1}.

ORSS is sometimes also referred to as Yule's Q. (:ref:`Stephenson, 2000 <Stephenson-2000>`).

Extreme Dependency Score (EDS)
------------------------------

Called "EDS" in CTS output :numref:`table_PS_format_info_CTS`

The extreme dependency score measures the association between forecast and observed rare events. EDS is defined as

.. math:: \text{EDS } = \frac{2 ln(\frac{n_{11} + n_{01}}{T})}{ln(\frac{n_{11}}{T})} - 1.

EDS can range from -1 to 1, with 0 representing no skill. A perfect forecast would have a value of EDS = 1. EDS is independent of bias, so should be presented along with the frequency bias statistic (:ref:`Stephenson et al., 2008 <Stephenson-2008>`).

Extreme Dependency Index (EDI)
------------------------------

Called "EDI" in CTS output :numref:`table_PS_format_info_CTS`

The extreme dependency index measures the association between forecast and observed rare events. EDI is defined as

.. math:: \text{EDI } = \frac{\log F - \log H}{\log F + \log H},

where *H* and *F* are the Hit Rate and False Alarm Rate, respectively.

EDI can range from :math:`-\infty` to 1, with 0 representing no skill. A perfect forecast would have a value of EDI = 1 (:ref:`Ferro and Stephenson, 2011 <Ferro-2011>`).

Symmetric Extreme Dependency Score (SEDS)
-----------------------------------------

Called "SEDS" in CTS output :numref:`table_PS_format_info_CTS`

The symmetric extreme dependency score measures the association between forecast and observed rare events. SEDS is defined as

.. math:: \text{SEDS } = \frac{2 \ln [\frac{(n_{11} + n_{01}) (n_{11} + n_{10})}{T^2}]}{\ln (\frac{n_{11}}{T})} - 1.

SEDS can range from :math:`-\infty` to 1, with 0 representing no skill. A perfect forecast would have a value of SEDS = 1 (:ref:`Ferro and Stephenson, 2011 <Ferro-2011>`).

Symmetric Extremal Dependency Index (SEDI)
------------------------------------------

Called "SEDI" in CTS output :numref:`table_PS_format_info_CTS`

The symmetric extremal dependency index measures the association between forecast and observed rare events. SEDI is defined as

.. math:: \text{SEDI } = \frac{\ln F - \ln H + \ln (1 - H) - \ln (1 - F)}{\ln F + \ln H + \ln (1 - H) + \ln (1 - F)},

where :math:`H = \frac{n_{11}}{n_{11} + n_{01}}` and :math:`F = \frac{n_{10}}{n_{00} + n_{10}}` are the Hit Rate and False Alarm Rate, respectively.

SEDI can range from :math:`-\infty` to 1, with 0 representing no skill. A perfect forecast would have a value of SEDI = 1. SEDI approaches 1 only as the forecast approaches perfection (:ref:`Ferro and Stephenson, 2011 <Ferro-2011>`).

Bias-Adjusted Gilbert Skill Score (BAGSS)
-----------------------------------------

Called "BAGSS" in CTS output :numref:`table_PS_format_info_CTS`

BAGSS is based on the GSS, but is corrected as much as possible for forecast bias (:ref:`Brill and Mesinger, 2009 <Brill-2009>`).

Economic Cost Loss Relative Value (ECLV)
----------------------------------------

Included in ECLV output :numref:`table_PS_format_info_ECLV`

The Economic Cost Loss Relative Value (ECLV) applies a weighting to the contingency table counts to determine the relative value of a forecast based on user-specific information. The cost is incurred to protect against an undesirable outcome, whether that outcome occurs or not. No cost is incurred if no protection is undertaken. Then, if the event occurs, the user sustains a loss. If the event does not occur, there is neither a cost nor a loss. The maximum forecast value is achieved when the cost/loss ratio equals the climatological probability. When this occurs, the ECLV is equal to the Hanssen and Kuipers discriminant. The Economic Cost Loss Relative Value is defined differently depending on whether the cost / loss ratio is lower than the base rate or higher. The ECLV is a function of the cost / loss ratio (cl), the hit rate (h), the false alarm rate (f), the miss rate (m), and the base rate (b).

For cost / loss ratio below the base rate, the ECLV is defined as:

.. math:: \text{ECLV } = \frac{(cl \ast (h + f - 1)) + m}{cl \ast (b - 1)}.

For cost / loss ratio above the base rate, the ECLV is defined as:

.. math:: \text{ECLV } = \frac{(cl \ast (h + f)) + m - b}{b \ast (cl - 1)}.

Stable Equitable Error in Probability Space (SEEPS)
---------------------------------------------------

Included in SEEPS output :numref:`table_PS_format_info_SEEPS` and SEEPS_MPR output :numref:`table_PS_format_info_SEEPS_MPR`

The SEEPS scoring matrix (equation 15 from :ref:`Rodwell et al, 2010 <Rodwell-2010>`) is:

.. math:: \{S^{S}_{vf}\} = \frac{1}{2}
  \begin{Bmatrix}
     0 & \frac{1}{1-p_1} & \frac{1}{p_3} + \frac{1}{1-p_1}\\
     \frac{1}{p_1} & 0 & \frac{1}{p_3}\\
     \frac{1}{p_1} + \frac{1}{1-p_3} & \frac{1}{1-p_3} & 0
  \end{Bmatrix}

In addition, Rodwell et al (2011) note that SEEPS can be written as the mean of two 2-category scores that individually assess the dry/light and light/heavy thresholds (:ref:`Rodwell et al., 2011 <Rodwell-2011>`). Each of these scores is like 1 – HK, but written as:

.. math:: \frac{n_{01}}{\text{Expected n}_{.1}} + \frac{n_{10}}{\text{Expected n}_{.0}}


where the word expected refers to the mean value deduced from the climatology, rather than the sample mean.

SEEPS scores are expected to lie between 0 and 1, with a perfect forecast having a value of 0. Individual values can be much larger than 1. Results can be presented as a skill score by using the value of 1 – SEEPS.

MET Verification Measures for Continuous Variables
==================================================

For continuous variables, many verification measures are based on the forecast error (i.e., **f - o**). However, it also is of interest to investigate characteristics of the forecasts, and the observations, as well as their relationship. These concepts are consistent with the general framework for verification outlined by :ref:`Murphy and Winkler, 1987 <Murphy-1987>`. The statistics produced by MET for continuous forecasts represent this philosophy of verification, which focuses on a variety of aspects of performance rather than a single measure.

The verification measures currently evaluated by the Point-Stat tool are defined and described in the subsections below. In these definitions, **f** represents the forecasts, **o** represents the observation, and **n** is the number of forecast-observation pairs.

Mean Forecast
-------------

Called "FBAR" in CNT output :numref:`table_PS_format_info_CNT`

Called "FBAR" in SL1L2 output :numref:`table_PS_format_info_SL1L2`

The sample mean forecast, FBAR, is defined as :math:`\bar{f} = \frac{1}{n} \sum_{i=1}^{n} f_i`.

Mean Observation
----------------

Called "OBAR" in CNT output :numref:`table_PS_format_info_CNT`

Called "OBAR" in SL1L2 output :numref:`table_PS_format_info_SL1L2`

The sample mean observation is defined as :math:`\bar{o} = \frac{1}{n} \sum_{i=1}^{n} o_i`.

Forecast Standard Deviation
---------------------------

Called "FSTDEV" in CNT output :numref:`table_PS_format_info_CNT`

The sample variance of the forecasts is defined as

.. math:: s_f^2 = \frac{1}{T - 1} \sum_{i=1}^T (f_i - \bar{f})^2 .

The forecast standard deviation is defined as :math:`s_f = \sqrt{s_f^2}`.

Observation Standard Deviation
------------------------------

Called "OSTDEV" in CNT output :numref:`table_PS_format_info_CNT`

The sample variance of the observations is defined as

.. math:: s_o^2 = \frac{1}{T-1} \sum_{i=1}^T (o_i - \bar{o})^2 .

The observed standard deviation is defined as :math:`s_o = \sqrt{s_o^2}`.

Pearson Correlation Coefficient
-------------------------------

Called "PR_CORR" in CNT output :numref:`table_PS_format_info_CNT`

The Pearson correlation coefficient, **r**, measures the strength of linear association between the forecasts and observations. The Pearson correlation coefficient is defined as:

.. math:: r = \frac{\sum_{i=1}^T (f_i - \bar{f})(o_i - \bar{o})}{\sqrt{\sum(f_i - \bar{f})^2} \sqrt{\sum(o_i - \bar{o})^2 }}

**r** can range between -1 and 1; a value of 1 indicates perfect correlation and a value of -1 indicates perfect negative correlation. A value of 0 indicates that the forecasts and observations are not correlated.

Spearman Rank Correlation Coefficient :math:`(\rho_{s})`
--------------------------------------------------------

Called "SP_CORR" in CNT :numref:`table_PS_format_info_CNT`

The Spearman rank correlation coefficient (:math:`\rho_{s}`) is a robust measure of association that is based on the ranks of the forecast and observed values rather than the actual values. That is, the forecast and observed samples are ordered from smallest to largest and rank values (from 1 to **n**, where **n** is the total number of pairs) are assigned. Tied values are assigned the mean of the ranks they span. The pairs of forecast-observed ranks are then used to compute a correlation coefficient, analogous to the Pearson correlation coefficient, **r**. MET computes :math:`\rho_{s}` in this way, as the Pearson correlation coefficient of the ranks.

A simpler formulation of the Spearman-rank correlation is based on differences between each of the pairs of ranks (denoted as :math:`d_{i}`):

.. math:: \rho_{s} = 1 - \frac{6}{n(n^2 - 1)} \sum_{i=1}^n d_i^2

This simpler formulation is exact only when there are no tied values. When ties are present, it differs from the Pearson correlation coefficient of the ranks.

When both the forecast and observation fields are precipitation, MET excludes the pairs in which both the forecast and observed values are zero before computing the ranks, for both :math:`\rho_{s}` and Kendall's :math:`\tau` (below). In computing :math:`\rho_{s}`, MET applies the matched pair weights, such as those requested by the **grid_weight_flag** or **point_weight_flag** configuration options. Kendall's :math:`\tau` counts each comparison equally and is not weighted.

Like **r**, the Spearman rank correlation coefficient ranges between -1 and 1; a value of 1 indicates perfect correlation and a value of -1 indicates perfect negative correlation. A value of 0 indicates that the forecasts and observations are not correlated.

Kendall's Tau Statistic ( :math:`\tau`)
---------------------------------------

Called "KT_CORR" in CNT output :numref:`table_PS_format_info_CNT`

Kendall's Tau statistic ( :math:`\tau`) is a robust measure of the level of association between the forecast and observation pairs. It is computed by comparing each ( :math:`f_{i}, o_{i}`) pair with every other ( :math:`f_{j}, o_{j}`) pair in the sample, for a total of :math:`n(n - 1) / 2` comparisons. Each comparison is classified as follows:

* Concordant, if the forecast and observation values are ordered the same way, that is, if :math:`f_i > f_j` and :math:`o_i > o_j`, or :math:`f_i < f_j` and :math:`o_i < o_j`.
* Discordant, if they are ordered in opposite ways, that is, if :math:`f_i > f_j` and :math:`o_i < o_j`, or :math:`f_i < f_j` and :math:`o_i > o_j`.
* A forecast tie, if :math:`f_i = f_j` and :math:`o_i \neq o_j`.
* An observation tie, if :math:`f_i \neq f_j` and :math:`o_i = o_j`.
* Not counted, if :math:`f_i = f_j` and :math:`o_i = o_j`.

Let :math:`N_C` be the number of concordant comparisons, :math:`N_D` the number of discordant comparisons, :math:`T_f` the number of forecast ties, and :math:`T_o` the number of observation ties. MET computes the tie-corrected version of the statistic, known as Kendall's :math:`\tau_b`:

.. math:: \tau = \frac{N_C - N_D}{\sqrt{(N_C + N_D + T_f)(N_C + N_D + T_o)}}

When there are no ties, the denominator reduces to :math:`n(n - 1) / 2`, and :math:`\tau` is the same as the simpler :math:`\tau_a` statistic, :math:`(N_C - N_D) / (n(n - 1) / 2)`.

Like **r** and :math:`\rho_{s}`, Kendall's Tau ( :math:`\tau`) ranges between -1 and 1; a value of 1 indicates perfect association (concordance) and a value of -1 indicates perfect negative association. A value of 0 indicates that the forecasts and observations are not associated.

Mean Error (ME)
---------------

Called "ME" in CNT output :numref:`table_PS_format_info_CNT`
Called "ME_OERR", "ME_GE_OBS", and "ME_LT_OBS" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The Mean Error, ME, is a measure of overall bias for continuous variables; in particular ME = Bias. It is defined as

.. math:: \text{ME} = \frac{1}{n} \sum_{i=1}^n (f_i - o_i) = \bar{f} - \bar{o} .

A perfect forecast has ME = 0.

Mean Error Squared (ME2)
------------------------

Called "ME2" in CNT output :numref:`table_PS_format_info_CNT`

The Mean Error Squared, ME2, is provided to give a complete breakdown of MSE in terms of squared Bias plus estimated variance of the error, as detailed below in the section on BCMSE. It is defined as :math:`\text{ME2} = \text{ME}^2`.

A perfect forecast has ME2 = 0.

Multiplicative Bias
-------------------

Called "MBIAS" in CNT output :numref:`table_PS_format_info_CNT`

Multiplicative bias is simply the ratio of the means of the forecasts and the observations: :math:`\text{MBIAS} = \bar{f} / \bar{o}`

Mean-Squared Error (MSE)
------------------------

Called "MSE" in CNT output :numref:`table_PS_format_info_CNT`

MSE measures the average squared error of the forecasts. Specifically, :math:`\text{MSE} = \frac{1}{n}\sum (f_{i} - o_{i})^{2}`.

Root-Mean-Squared Error (RMSE)
------------------------------

Called "RMSE" in CNT output :numref:`table_PS_format_info_CNT`
Called "RMSE" and "RMSE_OERR" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

RMSE is simply the square root of the MSE, :math:`\text{RMSE} = \sqrt{\text{MSE}}`.


Scatter Index (SI)
------------------

Called "SI" in CNT output :numref:`table_PS_format_info_CNT`

SI is the ratio of the root mean squared error to the average observation value, :math:`\text{SI} = \text{RMSE} / \text{OBAR}`.

Smaller values of SI indicate better agreement between the model and observations (less scatter on scatter plot).

Standard Deviation of the Error
-------------------------------

Called "ESTDEV" in CNT output :numref:`table_PS_format_info_CNT`

Bias-Corrected MSE
------------------

Called "BCMSE" in CNT output :numref:`table_PS_format_info_CNT`

MSE and RMSE are strongly impacted by large errors. They also are strongly impacted by large bias (ME) values. MSE and RMSE can range from 0 to infinity. A perfect forecast would have MSE = RMSE = 0.

MSE can be re-written as :math:`\text{MSE} = (\bar{f} - \bar{o})^{2} + s_{f}^{2} + s_{o}^{2} - 2s_{f} s_{o} r_{fo}`, where :math:`\bar{f} - \bar{o} = \text{ME}` and :math:`s_f^2 + s_o^2 - 2 s_f s_o r_{fo}` is the estimated variance of the error, :math:`s_{fo}^2`. Thus, :math:`\text{MSE} = \text{ME}^2 + s_{f-o}^2`. To understand the behavior of MSE, it is important to examine both of the terms of MSE, rather than examining MSE alone. Moreover, MSE can be strongly influenced by ME, as shown by this decomposition.

The standard deviation of the error, :math:`s_{f-o}`, is :math:`s_{f-o} = \sqrt{s_{f-o}^{2}} = \sqrt{s_{f}^{2} + s_{o}^{2} - 2 s_{f} s_{o} r_{fo}}`.

Note that the square of the standard deviation of the error (ESTDEV2) is sometimes called the "Bias-corrected MSE" (BCMSE) because it removes the effect of overall bias from the forecast-observation squared differences.

Mean Absolute Error (MAE)
-------------------------

Called "MAE" in CNT output :numref:`table_PS_format_info_CNT`
Called "MAE" and "MAE_OERR" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The Mean Absolute Error (MAE) is defined as :math:`\text{MAE} = \frac{1}{n} \sum|f_{i} - o_{i}|`.

MAE is less influenced by large errors and also does not depend on the mean error. A perfect forecast would have MAE = 0.

InterQuartile Range of the Errors (IQR)
---------------------------------------

Called "EIQR" in CNT output :numref:`table_PS_format_info_CNT`

The InterQuartile Range of the Errors (IQR) is the difference between the 75th and 25th percentiles of the errors. It is defined as :math:`\text{IQR} = p_{75} (f_i - o_i) - p_{25} (f_i - o_i)`.

IQR is another estimate of spread, similar to standard error, but is less influenced by large errors and also does not depend on the mean error. A perfect forecast would have IQR = 0.

Median Absolute Deviation (MAD)
-------------------------------

Called "MAD" in CNT output :numref:`table_PS_format_info_CNT`

The Median Absolute Deviation (MAD) is defined as :math:`\text{MAD} = \text{median}|f_i - o_i|`.

MAD is an estimate of spread, similar to standard error, but is less influenced by large errors and also does not depend on the mean error. A perfect forecast would have MAD = 0.

Mean Squared Error Skill Score
------------------------------

Called "MSESS" in CNT output :numref:`table_PS_format_info_CNT`

The Mean Squared Error Skill Score is one minus the ratio of the forecast MSE to some reference MSE, usually climatology. It is sometimes referred to as Murphy's Mean Squared Error Skill Score.

.. math:: \text{MSESS} = 1 - \frac{\text{MSE}_f}{\text{MSE}_r}

Root-Mean-Squared Forecast Anomaly
----------------------------------

Called "RMSFA" in CNT output :numref:`table_PS_format_info_CNT`

RMSFA is the square root of the average squared forecast anomaly. Specifically, :math:`\text{RMSFA} = \sqrt{\frac{1}{n} \sum(f_{i} - c_{i})^2}`.

Root-Mean-Squared Observation Anomaly
-------------------------------------

Called "RMSOA" in CNT output :numref:`table_PS_format_info_CNT`

RMSOA is the square root of the average squared observation anomaly. Specifically, :math:`\text{RMSOA} = \sqrt{\frac{1}{n} \sum(o_{i} - c_{i})^2}`.

Percentiles of the Errors
-------------------------

Called "E10", "E25", "E50", "E75", "E90" in CNT output :numref:`table_PS_format_info_CNT`

Percentiles of the errors provide more information about the distribution of errors than can be obtained from the mean and standard deviations of the errors. Percentiles are computed by ordering the errors from smallest to largest and computing the rank location of each percentile in the ordering, and matching the rank to the actual value. Percentiles can also be used to create box plots of the errors. In MET, the 0.10th, 0.25th, 0.50th, 0.75th, and 0.90th quantile values of the errors are computed.

Anomaly Correlation Coefficient
-------------------------------

Called "ANOM_CORR" and "ANOM_CORR_UNCNTR" for centered and uncentered versions in CNT output :numref:`table_PS_format_info_CNT`

The anomaly correlation coefficient is equivalent to the Pearson correlation coefficient, except that both the forecasts and observations are first adjusted by subtracting their corresponding climatology value. The anomaly is the difference between the individual forecast or observation and the typical situation, as measured by a forecast climatology (:math:`c_f`) and observation climatology (:math:`c_o`). It measures the strength of linear association between the forecast anomalies and observed anomalies. The anomaly correlation coefficient is defined as:

.. math:: \text{Anomaly Correlation} = \frac{\sum(f_i - {c_f}_i)(o_i - {c_o}_i)}{\sqrt{\sum(f_i - {c_f}_i)^2} \sqrt{\sum(o_i - {c_o}_i)^2}} .

The centered anomaly correlation coefficient (ANOM_CORR), which removes the mean error by subtracting the mean forecast and observed anomalies, is defined as:

.. only:: latex

  .. math:: \text{ANOM\_CORR } = \frac{ \overline{[(f - c_f) - \overline{(f - c_f)}][(o - c_o) - \overline{(o - c_o)}]}}{ \sqrt{ \overline{( (f - c_f) - \overline{(f - c_f)})^2} \overline{( (o - c_o) - \overline{(o - c_o)})^2}}}

.. only:: html

  .. math:: \text{ANOM_CORR } = \frac{ \overline{[(f - c_f) - \overline{(f - c_f)}][(o - c_o) - \overline{(o - c_o)}]}}{ \sqrt{ \overline{( (f - c_f) - \overline{(f - c_f)})^2} \overline{( (o - c_o) - \overline{(o - c_o)})^2}}}

The uncentered anomaly correlation coefficient (ANOM_CORR_UNCNTR), which does not subtract the mean anomalies and therefore includes the mean error, is defined as:

.. math:: \text{Anomaly Correlation Raw } = \frac{ \overline{(f - c_f)(o - c_o)}}{ \sqrt{\overline{(f - c_f)^2} \overline{(o - c_o)^2}}}

Anomaly correlation can range between -1 and 1; a value of 1 indicates perfect correlation and a value of -1 indicates perfect negative correlation. A value of 0 indicates that the forecast and observed anomalies are not correlated.

Partial Sums Lines (SL1L2, SAL1L2, VL1L2, VAL1L2)
-------------------------------------------------

:numref:`table_PS_format_info_SL1L2`, :numref:`table_PS_format_info_SAL1L2`, :numref:`table_PS_format_info_VL1L2`, and :numref:`table_PS_format_info_VAL1L2`

The SL1L2, SAL1L2, VL1L2, and VAL1L2 line types are used to store data summaries (e.g., partial sums) that can later be accumulated into verification statistics. These are divided according to scalar or vector summaries (S or V). The climate anomaly values (A) can be stored in place of the actuals, which is just a re-centering of the values around the climatological average. L1 and L2 refer to the L1 and L2 norms, the distance metrics commonly referred to as the "city block" and "Euclidean" distances. The city block is the absolute value of a distance while the Euclidean distance is the square root of the squared distance.

The partial sums can be accumulated over individual cases to produce statistics for a longer period without any loss of information because these sums are *sufficient* for resulting statistics such as RMSE, bias, correlation coefficient, and MAE (:ref:`Mood et al., 1974 <Mood-1974>`). Thus, the individual errors need not be stored, all of the information relevant to calculation of statistics are contained in the sums. As an example, the sum of all data points and the sum of all squared data points (or equivalently, the sample mean and sample variance) are *jointly sufficient* for estimates of the Gaussian distribution mean and variance.

*Minimally sufficient* statistics are those that condense the data most, with no loss of information. Statistics based on L1 and L2 norms allow for good compression of information. Statistics based on other norms, such as order statistics, do not result in good compression of information. For this reason, statistics such as RMSE are often preferred to statistics such as the median absolute deviation. The partial sums are not sufficient for order statistics, such as the median or quartiles.

Scalar L1 and L2 Values
-----------------------

Called "FBAR", "OBAR", "FOBAR", "FFBAR", "OOBAR", and "MAE" in SL1L2 output :numref:`table_PS_format_info_SL1L2`

These statistics are simply the 1st and 2nd moments of the forecasts, observations and errors:

.. math::
  \text{FBAR} = \text{Mean}(f) = \frac{1}{n} \sum_{i=1}^n f_i

  \text{OBAR} = \text{Mean}(o) = \frac{1}{n} \sum_{i=1}^n o_i

  \text{FOBAR} = \text{Mean}(fo) = \frac{1}{n} \sum_{i=1}^n f_i o_i

  \text{FFBAR} = \text{Mean}(f^2) = \frac{1}{n} \sum_{i=1}^n f_i^2

  \text{OOBAR} = \text{Mean}(o^2) = \frac{1}{n} \sum_{i=1}^n o_i^2

  \text{MAE} = \text{Mean}(|f - o|) = \frac{1}{n} \sum_{i=1}^n |f_i - o_i|

Some of the other statistics for continuous forecasts (e.g., RMSE) can be derived from these moments.

Scalar Anomaly L1 and L2 Values
-------------------------------

Called "FABAR", "OABAR", "FOABAR", "FFABAR", "OOABAR", and "MAE" in SAL1L2 output :numref:`table_PS_format_info_SAL1L2`

Computation of these statistics requires climatological values, where :math:`c_f` is the forecast climatology value and :math:`c_o` is the observation climatology value. These statistics are the 1st and 2nd moments of the scalar anomalies. The moments are defined as:

.. math::
  \text{FABAR} = \text{Mean}(f - c_f) = \frac{1}{n} \sum_{i=1}^n (f_i - {c_f}_i)

  \text{OABAR} = \text{Mean}(o - c_o) = \frac{1}{n} \sum_{i=1}^n (o_i - {c_o}_i)

  \text{FOABAR} = \text{Mean}[(f - c_f)(o - c_o)] = \frac{1}{n} \sum_{i=1}^n (f_i - {c_f}_i)(o_i - {c_o}_i)

  \text{FFABAR} = \text{Mean}[(f - c_f)^2] = \frac{1}{n} \sum_{i=1}^n (f_i - {c_f}_i)^2

  \text{OOABAR} = \text{Mean}[(o - c_o)^2] = \frac{1}{n} \sum_{i=1}^n (o_i - {c_o}_i)^2

  \text{MAE} = \text{Mean}(|(f - c_f) - (o - c_o)|) = \frac{1}{n} \sum_{i=1}^n |(f_i - {c_f}_i) - (o_i - {c_o}_i)|

Vector L1 and L2 Values
-----------------------

Called "UFBAR", "VFBAR", "UOBAR", "VOBAR", "UVFOBAR", "UVFFBAR", and "UVOOBAR" in VL1L2 output :numref:`table_PS_format_info_VL1L2`

These statistics are the moments for wind vector values, where :math:`u` is the E-W wind component and :math:`v` is the N-S wind component ( :math:`u_f` is the forecast E-W wind component; :math:`u_o` is the observed E-W wind component; :math:`v_f` is the forecast N-S wind component; and :math:`v_o` is the observed N-S wind component). The following measures are computed:

.. math::
  \text{UFBAR} = \text{Mean}(u_f) = \frac{1}{n} \sum_{i=1}^n u_{fi}

  \text{VFBAR} = \text{Mean}(v_f) = \frac{1}{n} \sum_{i=1}^n v_{fi}

  \text{UOBAR} = \text{Mean}(u_o) = \frac{1}{n} \sum_{i=1}^n u_{oi}

  \text{VOBAR} = \text{Mean}(v_o) = \frac{1}{n} \sum_{i=1}^n v_{oi}

  \text{UVFOBAR} = \text{Mean}(u_f u_o + v_f v_o) = \frac{1}{n} \sum_{i=1}^n (u_{fi} u_{oi} + v_{fi} v_{oi})

  \text{UVFFBAR} = \text{Mean}(u_f^2 + v_f^2) = \frac{1}{n} \sum_{i=1}^n (u_{fi}^2 + v_{fi}^2)

  \text{UVOOBAR} = \text{Mean}(u_o^2 + v_o^2) = \frac{1}{n} \sum_{i=1}^n (u_{oi}^2 + v_{oi}^2)

Vector Anomaly L1 and L2 Values
-------------------------------

Called "UFABAR", "VFABAR", "UOABAR", "VOABAR", "UVFOABAR", "UVFFABAR", and "UVOOABAR" in VAL1L2 output :numref:`table_PS_format_info_VAL1L2`

These statistics require climatological values for the wind vector components, where :math:`{u_c}_f` and :math:`{v_c}_f` are the forecast climatology vectors and :math:`{u_c}_o` and :math:`{v_c}_o` are the observation climatology vectors. The measures are defined below:

.. math::
  \text{UFABAR} = \text{Mean}(u_f - {u_c}_f) = \frac{1}{n} \sum_{i=1}^n ({u_f}_i - {{u_c}_f}_i)

  \text{VFBAR} = \text{Mean}(v_f - {v_c}_f) = \frac{1}{n} \sum_{i=1}^n ({v_f}_i - {{v_c}_f}_i)

  \text{UOABAR} = \text{Mean}(u_o - {u_c}_o) = \frac{1}{n} \sum_{i=1}^n ({u_o}_i - {{u_c}_o}_i)

  \text{VOABAR} = \text{Mean}(v_o - {v_c}_o) = \frac{1}{n} \sum_{i=1}^n ({v_o}_i - {{v_c}_o}_i)

  \text{UVFOABAR} &= \text{Mean}[(u_f - {u_c}_f)(u_o - {u_c}_o) + (v_f - {v_c}_f)(v_o - {v_c}_o)] \\
                  &= \frac{1}{n} \sum_{i=1}^n ({u_f}_i - {{u_c}_f}_i) + ({u_o}_i - {{u_c}_o}_i) + ({v_f}_i - {{v_c}_f}_i)({v_o}_i - {{v_c}_o}_i)

  \text{UVFFABAR} &= \text{Mean}[(u_f - {u_c}_f)^2 + (v_f - {v_c}_f)^2] \\
                  &= \frac{1}{n} \sum_{i=1}^n (({u_f}_i - {{u_c}_f}_i)^2 + ({v_f}_i - {{v_c}_f}_i)^2)

  \text{UVOOABAR} &= \text{Mean}[(u_o - {u_c}_o)^2 + (v_o - {v_c}_o)^2] \\
                  &= \frac{1}{n} \sum_{i=1}^n (({u_o}_i - {{u_c}_o}_i)^2 + ({v_o}_i - {{v_c}_o}_i)^2)

Gradient Values
---------------

Called "TOTAL", "FGBAR", "OGBAR", "MGBAR", "EGBAR", "S1", "S1_OG", "FGOG_RATIO", "FGMAG", "OGMAG", "MAG_RMSE", and "LAPLACE_RMSE" in GRAD output :numref:`table_GS_format_info_GRAD`

These statistics are only computed by the Grid-Stat tool and require vectors. Here :math:`\nabla` is the gradient operator, which in this application signifies the difference between adjacent grid points in both the grid-x and grid-y directions. TOTAL is the count of grid locations used in the calculations. The remaining measures are defined below:

.. math::
  \text{FGBAR} = \text{Mean}|\nabla f| = \frac{1}{n} \sum_{i=1}^n | \nabla f_i|

  \text{OGBAR} = \text{Mean}|\nabla o| = \frac{1}{n} \sum_{i=1}^n | \nabla o_i|

  \text{MGBAR} = \text{Max(FGBAR, OGBAR)}

  \text{EGBAR} = \text{Mean}|\nabla f - \nabla o| = \frac{1}{n} \sum_{i=1}^n | \nabla f_i - \nabla o_i|

  \text{S1} = 100 \frac{\sum_{i=1}^n (w_i (e_g))}{\sum_{i=1}^n (w_i (G_L))}_i ,

where the weights are applied at each grid location, with values assigned according to the weight option specified in the configuration file. The components of the :math:`S1` equation are as follows:

.. math::
  e_g = (\vert \frac{\delta}{\delta x}(f - o)\vert + \vert \frac{\delta}{\delta y}(f - o)\vert)

  G_L = \text{max }(\vert \frac{\delta f}{\delta x}\vert,\vert \frac{\delta o}{\delta x}\vert) + \text{max }(\vert \frac{\delta f}{\delta y}\vert,\vert \frac{\delta o}{\delta y}|)


.. only:: latex

  .. math::

    \text{S1\_OG} = \frac{\text{EGBAR}}{\text{OGBAR}}

    \text{FGOG\_RATIO} = \frac{\text{FGBAR}}{\text{OGBAR}}

.. only:: html

  .. math::

    \text{S1_OG} = \frac{\text{EGBAR}}{\text{OGBAR}}

    \text{FGOG_RATIO} = \frac{\text{FGBAR}}{\text{OGBAR}}

The following statistics are computed using the magnitude of the vectors formed by the forecast and observation gradients in the grid-x and grid-y directions.

.. math::
  \text{FGMAG} = \text{Mean}(|| \nabla f ||) = \frac{1}{n} \sum_{i=1}^n \sqrt{\nabla {f_x}_i^2 + \nabla {f_y}_i^2}

  \text{OGMAG} = \text{Mean}(|| \nabla o ||) = \frac{1}{n} \sum_{i=1}^n \sqrt{\nabla {o_x}_i^2 + \nabla {o_y}_i^2}

.. only:: latex

  .. math::

    \text{MAG\_RMSE} = \sqrt{ \frac{1}{n} \sum_{i=1}^n {(|| \nabla f_i || - || \nabla o_i ||)}^2 }

.. only:: html

  .. math::

    \text{MAG_RMSE} = \sqrt{ \frac{1}{n} \sum_{i=1}^n {(|| \nabla f_i || - || \nabla o_i ||)}^2 }

Laplace RMSE is very similar to gradient RMSE, but instead of taking the magnitude of the gradient vector at each
point, we compute the divergence of the gradient.

.. only:: latex

  .. math::

    \text{LAPLACE\_RMSE} = \sqrt{ \frac{1}{n} \sum_{i=1}^n { ((\nabla {f_x}_i + \nabla {f_y}_i) - (\nabla {o_x}_i + \nabla {o_y}_i))^2 }}

.. only:: html

  .. math::

    \text{LAPLACE_RMSE} = \sqrt{ \frac{1}{n} \sum_{i=1}^n { ((\nabla {f_x}_i + \nabla {f_y}_i) - (\nabla {o_x}_i + \nabla {o_y}_i))^2 }}

MET Verification Measures for Probabilistic Forecasts
=====================================================

The results of the probabilistic verification methods that are included in the Point-Stat, Grid-Stat, and Stat-Analysis tools are summarized using a variety of measures. MET treats probabilistic forecasts as categorical, divided into bins by user-defined thresholds between zero and one. For the categorical measures, if a forecast probability is specified in a formula, the midpoint value of the bin is used. These measures include the Brier Score (BS) with confidence bounds (:ref:`Bradley, 2008 <Bradley-2008>`); the joint distribution, calibration-refinement, likelihood-base rate (:ref:`Wilks, 2011 <Wilks-2011>`); and receiver operating characteristic information. Using these statistics, reliability and discrimination diagrams can be produced.

The verification statistics for probabilistic forecasts of dichotomous variables are formulated using a contingency table such as the one shown in :numref:`table_cont_table_counts`. In this table f represents the forecasts and o represents the observations; the two possible forecast and observation values are represented by the values 0 and 1. The values in :numref:`table_cont_table_counts` are counts of the number of occurrences of all possible combinations of forecasts and observations.

.. _table_cont_table_counts:

.. list-table::  2x2 contingency table in terms of counts. The :math:`\mathbf{n_{ij}}` values in the table represent the counts in each forecast-observation category, where **i** represents the forecast and **j** represents the observations. The "." symbols in the total cells represent sums across categories.
  :widths: auto
  :header-rows: 1

  * - Forecast
    - Observation
    -
    - Total
  * -
    - **o = 1** (e.g., "Yes")
    - **o = 0** (e.g., "No")
    -
  * - :math:`p_1` = midpoint of (0 and threshold1)
    - :math:`n_{11}`
    - :math:`n_{10}`
    - :math:`n_{1.} = n_{11} + n_{10}`
  * - :math:`p_2` = midpoint of (threshold1 and threshold2)
    - :math:`n_{21}`
    - :math:`n_{20}`
    - :math:`n_{2.} = n_{21} + n_{20}`
  * - . . .
    - . . .
    - . . .
    - . . .
  * - :math:`p_j` = midpoint of (threshold **i** and 1)
    - **n**
    - :math:`n_{i0}`
    - :math:`n_j = n_{j1} + n_{j0}`
  * - Total
    - :math:`n_{.1} = \sum n_{i1}`
    - :math:`n_{.0} = \sum n_{i0}`
    - :math:`\mathbf{T} = \sum n_i`


Reliability
-----------

Called "RELIABILITY" in PSTD output :numref:`table_PS_format_info_PSTD`

A component of the Brier score. Reliability measures the average difference between forecast probability and average observed frequency. Ideally, this measure should be zero as larger numbers indicate larger differences. For example, on occasions when rain is forecast with 50% probability, it should actually rain half the time.

.. math:: \text{Reliability} = \frac{1}{T} \sum n_i (p_i - \bar{o}_i)^2

Resolution
----------

Called "RESOLUTION" in PSTD output :numref:`table_PS_format_info_PSTD`

A component of the Brier score that measures how well forecasts divide events into subsets with different outcomes. Larger values of resolution are best since it is desirable for event frequencies in the subsets to be different than the overall event frequency.

.. math:: \text{Resolution} = \frac{1}{T} n_{i.}(\bar{o}_i - \bar{o})^2

Uncertainty
-----------

Called "UNCERTAINTY" in PSTD output :numref:`table_PS_format_info_PSTD`

A component of the Brier score. For probabilistic forecasts, uncertainty is a function only of the frequency of the event. It does not depend on the forecasts, thus there is no ideal or better value. Note that uncertainty is equivalent to the variance of the event occurrence.

.. math:: \text{Uncertainty} = \frac{n_{.1}}{T}(1 - \frac{n_{.1}}{T})

Brier Score
-----------

Called "BRIER" in PSTD output :numref:`table_PS_format_info_PSTD`

The Brier score is the mean squared probability error. In MET, the Brier Score (BS) is calculated from the **nx2** contingency table via the following equation:

.. math:: \text{BS} = \frac{1}{T} \sum_{i=1}^K [n_{i1} (1 - p_i)^2 + n_{i0} p_i^2]

The equation you will most often see in references uses the individual probability forecasts ( :math:`p_{i}`) and the corresponding observations ( :math:`o_{i}`), and is given as :math:`\text{BS} = \frac{1}{T}\sum (p_i - o_i)^2`. This equation is equivalent when the midpoints of the binned probability values are used as the :math:`p_i` .

BS can be partitioned into three terms: (1) reliability, (2) resolution, and (3) uncertainty (:ref:`Murphy, 1987 <Murphy-1987>`).

.. math:: \text{BS} = \frac{1}{T} \sum_i (p_i - o_i)^2 = \frac{1}{T} \sum n_{i.} (p_i - \bar{o}_i)^2 - \frac{1}{T} \sum n_{i.} (\bar{o}_i - \bar{o})^2 + \bar{o}(1 - \bar{o})

This score is sensitive to the base rate or climatological frequency of the event. Forecasts of rare events can have a good BS without having any actual skill. Since Brier score is a measure of error, smaller values are better.

Brier Skill Score (BSS)
-----------------------

Called "BSS" and "BSS_SMPL" in PSTD output :numref:`table_PS_format_info_PSTD`

BSS is a skill score based on the Brier Scores of the forecast and a reference forecast, such as climatology. BSS is defined as

.. math:: \text{BSS} = 1 - \frac{\text{BS}_{fcst}}{\text{BS}_{ref}}.

BSS is computed using the climatology specified in the configuration file while BSS_SMPL is computed using the sample climatology of the current set of observations.

OY_TP - Observed Yes Total Proportion
-------------------------------------

Called "OY_TP" in PJC output :numref:`table_PS_format_info_PJC`

This is the cell probability for row **i**, column **j=1** (observed event), a part of the joint distribution (:ref:`Wilks, 2011 <Wilks-2011>`). Along with ON_TP, this set of measures provides information about the joint distribution of forecasts and events. There are no ideal or better values.

.. math:: \text{OYTP}(i) = \frac{n_{i1}}{T} = \text{probability}(o_{i1})

ON_TP - Observed No Total Proportion
------------------------------------

Called "ON_TP" in PJC output :numref:`table_PS_format_info_PJC`

This is the cell probability for row **i**, column **j=0** (observed non-event), a part of the joint distribution (:ref:`Wilks, 2011 <Wilks-2011>`). Along with OY_TP, this set of measures provides information about the joint distribution of forecasts and events. There are no ideal or better values.

.. math:: \text{ONTP}(i) = \frac{n_{i0}}{T} = \text{probability}(o_{i0})

Calibration
-----------

Called "CALIBRATION" in PJC output :numref:`table_PS_format_info_PJC`

Calibration is the conditional probability of an event given each probability forecast category (i.e., each row in the **nx2** contingency table). This set of measures is paired with refinement in the calibration-refinement factorization discussed in :ref:`Wilks, 2011 <Wilks-2011>`. A well-calibrated forecast will have calibration values that are near the forecast probability. For example, a 50% probability of precipitation should ideally have a calibration value of 0.5. If the calibration value is higher, then the probability has been underestimated, and vice versa.

.. math:: \text{Calibration}(i) = \frac{n_{i1}}{n_{1.}} = \text{probability}(o_1|p_i)

Refinement
----------

Called "REFINEMENT" in PJC output :numref:`table_PS_format_info_PJC`

The relative frequency associated with each forecast probability, sometimes called the marginal distribution or row probability. This measure ignores the event outcome, and simply provides information about the frequency of forecasts for each probability category. This set of measures is paired with the calibration measures in the calibration-refinement factorization discussed by :ref:`Wilks, 2011 <Wilks-2011>`.

.. math:: \text{Refinement}(i) = \frac{n_{i.}}{T} = \text{probability}(p_i)

Likelihood
----------

Called "LIKELIHOOD" in PJC output :numref:`table_PS_format_info_PJC`

Likelihood is the conditional probability for each forecast category (row) given an event and a component of the likelihood-base rate factorization; see :ref:`Wilks, 2011 <Wilks-2011>` for details. This set of measures considers the distribution of forecasts for only the cases when events occur. Thus, as the forecast probability increases, so should the likelihood. For example, 10% probability of precipitation forecasts should have a much smaller likelihood value than 90% probability of precipitation forecasts.

.. math:: \text{Likelihood}(i) = \frac{n_{i1}}{n_{.1}} = \text{probability}(p_i|o_1)

Likelihood values are also used to create "discrimination" plots that compare the distribution of forecast values for events to the distribution of forecast values for non-events. These plots show how well the forecasts categorize events and non-events. The distribution of forecast values for non-events can be derived from the POFD values computed by MET for the user-specified thresholds.

Base Rate
---------

Called "BASER" in PJC output :numref:`table_PS_format_info_PJC`

This is the probability of an event for each forecast category :math:`p_i` (row), i.e., the conditional base rate. This set of measures is paired with likelihood in the likelihood-base rate factorization, see :ref:`Wilks, 2011 <Wilks-2011>` for further information. This measure is calculated for each row of the contingency table. Ideally, the event should become more frequent as the probability forecast increases.

.. math:: \text{Base Rate}(i) = \frac{n_{i1}}{n_{i.}} = \text{probability}(o_{i1})

Reliability Diagram
-------------------

The reliability diagram is a plot of the observed frequency of events versus the forecast probability of those events, with the range of forecast probabilities divided into categories.

The ideal forecast (i.e., one with perfect reliability) has conditional observed probabilities that are equivalent to the forecast probability, on average. On a reliability plot, this equivalence is represented by the one-to-one line (the solid line in the figure below). So, better forecasts are closer to the diagonal line and worse ones are farther away. The distance of each point from the diagonal gives the conditional bias. Points that lie below the diagonal line indicate over-forecasting; in other words, the forecast probabilities are too large. The forecast probabilities are too low when the points lie above the line. The reliability diagram is conditioned on the forecasts so it is often used in combination with the ROC, which is conditioned on the observations, to provide a "complete" representation of the performance of probabilistic forecasts.

.. _appendixC-rel_diag:

.. figure:: figure/appendixC-rel_diag.jpg

  Example of Reliability Diagram

Receiver Operating Characteristic
---------------------------------

MET produces hit rate (POD) and false alarm rate (POFD) values for each user-specified threshold. This information can be used to create a scatter plot of POFD vs. POD. When the points are connected, the plot is generally referred to as the receiver operating characteristic (ROC) curve (also called the "relative operating characteristic" curve). See the area under the ROC curve (AUC) entry for related information.

A ROC plot is shown for an example set of forecasts, with a solid line connecting the points for six user-specified thresholds (0.25, 0.35, 0.55, 0.65, 0.75, 0.85). The diagonal dashed line indicates no skill while the dash-dot line shows the ROC for a perfect forecast.

A ROC curve shows how well the forecast discriminates between two outcomes, so it is a measure of resolution. The ROC is invariant to linear transformations of the forecast, and is thus unaffected by bias. An unbiased (i.e., well-calibrated) forecast can have the same ROC as a biased forecast, though most would agree that an unbiased forecast is "better". Since the ROC is conditioned on the observations, it is often paired with the reliability diagram, which is conditioned on the forecasts.

.. _appendixC-roc_example:

.. figure:: figure/appendixC-roc_example.jpg

  Example of ROC Curve

Area Under the ROC Curve (AUC)
------------------------------

Called "ROC_AUC" in PSTD output :numref:`table_PS_format_info_PSTD`

The area under the receiver operating characteristic (ROC) curve is often used as a single summary measure. A larger AUC is better. A perfect forecast has AUC=1. Though the minimum value is 0, an AUC of 0.5 indicates no skill.

The area under the curve can be estimated in a variety of ways. In MET, the simplest trapezoid method is used to calculate the area. AUC is calculated from the series of hit rate (POD) and false alarm rate (POFD) values (see the ROC entry below) for each user-specified threshold.

.. math:: \text{AUC} = \frac{1}{2} \sum_{i=1}^{Nthresh} (\text{POD}_{i+1} + \text{POD}_i)(\text{POFD}_{i+1} - \text{POFD}_i)

.. _App_C-ensemble:

MET Verification Measures for Ensemble Forecasts
================================================

RPS
---

Called "RPS" in RPS output :numref:`table_ES_header_info_es_out_RPS`

While the above probabilistic verification measures utilize dichotomous observations, the Ranked Probability Score (RPS, :ref:`Epstein, 1969 <Epstein-1969>`, :ref:`Murphy, 1969 <Murphy-1969>`) is the only probabilistic verification measure for discrete multiple-category events available in MET. It is assumed that the categories are ordinal as nominal categorical variables can be collapsed into sequences of binary predictands, which can in turn be evaluated with the above measures for dichotomous variables (:ref:`Wilks, 2011 <Wilks-2011>`). The RPS is the multi-category extension of the Brier score (:ref:`Tödter and Ahrens, 2012 <Tödter-2012>`), and is a proper score (:ref:`Mason, 2008 <Mason-2008>`).

Let :math:`\text{J}` be the number of categories, then both the forecast, :math:`\text{f} = (f_1,…,f_J)`, and observation, :math:`\text{o} = (o_1,…,o_J)`, are length-:math:`\text{J}` vectors, where the components of :math:`\text{f}` include the probabilities forecast for each category :math:`\text{1,…,J}` and :math:`\text{o}` contains 1 in the category that is realized and zero everywhere else. The cumulative forecasts, :math:`F_m`, and observations, :math:`O_m`, are defined to be:

:math:`F_m = \sum_{j=1}^m (f_j)` and :math:`O_m = \sum_{j=1}^m (o_j), m = 1,…,J`.


To clarify, :math:`F_1 = f_1` is the first component of :math:`F_m`, :math:`F_2 = f_1+f_2`, etc., and :math:`F_J = 1`. Similarly, if :math:`o_j = 1` and :math:`i < j`, then :math:`O_i = 0` and when :math:`i >= j`, :math:`O_i = 1`, and of course, :math:`O_J = 1`. Since :math:`F_J - O_J = 0`, the J-th term contributes nothing. Finally, the RPS is defined to be:

.. math:: \text{RPS} = \frac{1}{J - 1} \sum_{m=1}^{J - 1} (F_m - O_m)^2 = \frac{1}{J - 1} \sum_{m=1}^{J - 1} BS_m,

where :math:`BS_m` is the Brier score for the m-th cumulative category (:ref:`Tödter and Ahrens, 2012 <Tödter-2012>`). MET normalizes the RPS by :math:`\text{J} - 1`, where :math:`\text{J}` is the number of categories, so that it ranges from 0 to 1, as the Brier score does. When the RPS is computed from the ensemble member values and the forecast probability category thresholds, it also lends itself to a decomposition into reliability, resolution and uncertainty components. Each component is averaged over the categories in the same way, and they are written to the columns named "RPS_REL", "RPS_RES" and "RPS_UNC" in RPS output :numref:`table_ES_header_info_es_out_RPS`. These columns are reported as NA when the RPS is computed from pre-computed binned probabilities (**is_prob** = TRUE, as described in :numref:`ensemble-stat`) and when the Stat-Analysis tool aggregates RPS lines.

CRPS
----

Called "CRPS", "CRPSCL", "CRPS_EMP", "CRPS_EMP_FAIR" and "CRPSCL_EMP" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The continuous ranked probability score (CRPS) is the integral, over all possible thresholds, of the Brier scores (:ref:`Gneiting et al., 2005 <Gneiting-2005>`). In MET, the CRPS is calculated two ways: using a normal distribution fit to the ensemble forecasts (CRPS and CRPSCL), and using the empirical ensemble distribution (CRPS_EMP and CRPSCL_EMP). The empirical ensemble CRPS can be adjusted (bias corrected) by subtracting 1/(2*m) times the mean absolute difference of the ensemble members, where m is the ensemble size. This is reported as a separate statistic called CRPS_EMP_FAIR. In some cases, use of other distributions would be better.

WARNING: The normal distribution is probably a good fit for temperature and pressure, and possibly a not horrible fit for winds. However, the normal approximation will not work on most precipitation forecasts and may fail for many other atmospheric variables.

Closed form expressions for the CRPS are difficult to define when using data rather than distribution functions. However, if a normal distribution can be assumed, then the following equation gives the CRPS for each individual observation (denoted by a lowercase crps) and the corresponding distribution of forecasts.

.. math:: \text{crps}_i (N( \mu, \sigma^2),y) = \sigma ( \frac{y - \mu}{\sigma} (2 \Phi (\frac{y - \mu}{\sigma}) -1) + 2 \phi (\frac{y - \mu}{\sigma}) - \frac{1}{\sqrt{\pi}})

In this equation, y represents the observed value. The estimated mean and standard deviation of the ensemble forecasts ( :math:`\mu \text{ and } \sigma`) are used as the parameters of the normal distribution. The values of the normal distribution are represented by the probability density function (PDF) denoted by :math:`\phi` and the cumulative distribution function (CDF), denoted in the above equation by :math:`\Phi`.

The overall CRPS is calculated as the average of the individual measures. In equation form:

.. math:: \text{CRPS} = \text{average(crps) } = \frac{1}{N} \sum_{i=1}^N \text{crps}_i

The score can be interpreted as a continuous version of the mean absolute error (MAE). Thus, the score is negatively oriented, so smaller is better. Further, similar to MAE, bias will inflate the CRPS. Thus, bias should also be calculated and considered when judging forecast quality using CRPS.

To calculate crps_emp_fair (bias adjusted, empirical ensemble CRPS) for each individual observation with m ensemble members:

.. only:: latex

  .. math:: \text{crps\_emp\_fair}_i = \text{crps\_emp}_i - \frac{1}{2*m} *  \frac{1}{m*(m-1)} \sum_{i \neq j}|f_{i} - f_{j}|

.. only:: html

  .. math:: \text{crps_emp_fair}_i = \text{crps_emp}_i - \frac{1}{2*m} *  \frac{1}{m*(m-1)} \sum_{i \neq j}|f_{i} - f_{j}|

The overall CRPS_EMP_FAIR is calculated as the average of the individual measures. In equation form:

.. only:: latex

  .. math:: \text{CRPS\_EMP\_FAIR} = \text{average(crps\_emp\_fair) } = \frac{1}{N} \sum_{i=1}^N \text{crps\_emp\_fair}_i

.. only:: html

  .. math:: \text{CRPS_EMP_FAIR} = \text{average(crps_emp_fair) } = \frac{1}{N} \sum_{i=1}^N \text{crps_emp_fair}_i

Ensemble Mean Absolute Difference
---------------------------------

Called "SPREAD_MD" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The ensemble mean absolute difference is an alternative measure of ensemble spread. It is computed for each individual observation (denoted by a lowercase spread_md) with m ensemble members:

.. only:: latex

  .. math:: \text{spread\_md}_i = \frac{1}{m*(m-1)} \sum_{i \neq j}|f_{i} - f_{j}|

.. only:: html

  .. math:: \text{spread_md}_i = \frac{1}{m*(m-1)} \sum_{i \neq j}|f_{i} - f_{j}|

The overall SPREAD_MD is calculated as the average of the individual measures. In equation form:

.. only:: latex

  .. math:: \text{SPREAD\_MD} = \text{average(spread\_md) } = \frac{1}{N} \sum_{i=1}^N \text{spread\_md}_i

.. only:: html

  .. math:: \text{SPREAD_MD} = \text{average(spread_md) } = \frac{1}{N} \sum_{i=1}^N \text{spread_md}_i

A perfect forecast would have ensemble mean absolute difference = 0.

CRPS Skill Score
----------------

Called "CRPSS" and "CRPSS_EMP" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The continuous ranked probability skill score (CRPSS) is similar to the MSESS and the BSS, in that it compares its namesake score to that of a reference forecast to produce a positively oriented score between 0 and 1.

.. math:: \text{CRPSS} = 1 - \frac{\text{CRPS}_{fcst}}{ \text{CRPS}_{ref}}

For the normal distribution fit (CRPSS), the reference CRPS is computed using the climatological mean and standard deviation. For the empirical distribution (CRPSS_EMP), the reference CRPS is computed by sampling from the assumed normal climatological distribution defined by the mean and standard deviation.

Bias Ratio
----------

Called "BIAS_RATIO" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The bias ratio (BIAS_RATIO) is computed when verifying an ensemble against gridded analyses or point observations. It is defined as the mean error (ME) of ensemble member values greater than or equal to the observation value to which they are matched divided by the absolute value of the mean error (ME) of ensemble member values less than the observation values.

.. only:: latex

  .. math:: \text{BIAS\_RATIO} = \frac{ \text{ME}_{f >= o} }{ |\text{ME}_{f < o}| }

.. only:: html

  .. math:: \text{BIAS_RATIO} = \frac{ \text{ME}_{f >= o} }{ |\text{ME}_{f < o}| }

A perfect forecast has ME = 0. Since BIAS_RATIO is computed as the high bias (ME_GE_OBS) divided by the absolute value of the low bias (ME_LT_OBS), a perfect forecast has BIAS_RATIO = 0/0, which is undefined. In practice, the high and low bias values are unlikely to be 0.

The range for BIAS_RATIO is 0 to infinity. A score of 1 indicates that the high and low biases are equal. A score greater than 1 indicates that the high bias is larger than the magnitude of the low bias. A score less than 1 indicates the opposite behavior.

IGN
---

Called "IGN" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

The ignorance score (IGN) is the negative logarithm of a predictive probability density function (:ref:`Gneiting et al., 2005 <Gneiting-2005>`). In MET, the IGN is calculated based on a normal approximation to the forecast distribution (i.e., a normal pdf is fit to the forecast values). This approximation may not be valid, especially for discontinuous forecasts like precipitation, and also for very skewed forecasts. For a single normal distribution **N** with parameters :math:`\mu \text{ and } \sigma`, the ignorance score is

.. math:: \text{ign} (N( \mu, \sigma),y) = \frac{1}{2} \ln (2 \pi \sigma^2 ) + \frac{(y - \mu)^2}{2\sigma^2}.

Accumulation of the ignorance score for many forecasts is via the average of individual ignorance scores. This average ignorance score is the value output by the MET software. Like many error statistics, the IGN is negatively oriented, so smaller numbers indicate better forecasts.

PIT
---

Called "PIT" in ORANK output :numref:`table_ES_header_info_es_out_ORANK`

The probability integral transform (PIT) is the analog of the rank histogram for a probability distribution forecast (:ref:`Dawid, 1984 <Dawid-1984>`). Its interpretation is the same as that of the verification rank histogram: Calibrated probabilistic forecasts yield PIT histograms that are flat, or uniform. Under-dispersed (not enough spread in the ensemble) forecasts have U-shaped PIT histograms while over-dispersed forecasts have bell-shaped histograms. In MET, the PIT calculation uses a normal distribution fit to the ensemble forecasts. In many cases, use of other distributions would be better.

Observation Error Logarithmic Scoring Rules
-------------------------------------------

Called "IGN_CONV_OERR" and "IGN_CORR_OERR" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

One approach that is used to take observation error into account in a summary measure is to add error to the forecast by a convolution with the observation model (e.g., :ref:`Anderson, 1996 <Andersen-1996>`; :ref:`Hamill, 2001 <Hamill-2001>`; :ref:`Saetra et al., 2004 <Saetra-2004>`; :ref:`Bröcker and Smith, 2007 <Bröcker-2007>`; :ref:`Candille et al., 2007 <Candille-2007>`; :ref:`Candille and Talagrand, 2008 <Candille-2008>`; :ref:`Röpnack et al., 2013 <Röpnack-2013>`). Specifically, suppose :math:`y=x+w`, where :math:`y` is the observed value, :math:`x` is the true value, and :math:`w` is the error. Then, if :math:`f` is the density forecast for :math:`x` and :math:`\nu` is the observation model, then the implied density forecast for :math:`y` is given by the convolution:

.. math:: (f*\nu)(y) = \int\nu(y|x)f(x)dx

:ref:`Ferro, 2017 <Ferro-2017>` gives the error-convolved version of the ignorance scoring rule (referred to therein as the error-convolved logarithmic scoring rule), which is proper under the model where :math:`w\sim N(0,c^2)`) when the forecast for :math:`x` is :math:`N(\mu,\sigma^2)` with density function :math:`f`, by

.. only:: latex

  .. math:: \text{IGN\_CONV\_OERR} = s(f,y) = \frac{1}{2}\log(2 \pi (\sigma^2 + c^2)) + \frac{(y - \mu)^2}{2 (\sigma^2 + c^2)}

.. only:: html

  .. math:: \text{IGN_CONV_OERR} = s(f,y) = \frac{1}{2}\log(2 \pi (\sigma^2 + c^2)) + \frac{(y - \mu)^2}{2 (\sigma^2 + c^2)}

Another approach to incorporation of observation uncertainty into a measure is the error-correction approach. The approach merely ensures that the scoring rule, :math:`s`, is unbiased for a scoring rule :math:`s_0` if they have the same expected value. :ref:`Ferro, 2017 <Ferro-2017>` gives the error-corrected ignorance scoring rule (which is also proper when :math:`w\sim N(0,c^2)`) as

.. only:: latex

  .. math:: \text{IGN\_CORR\_OERR} = s(f,y) = \frac{1}{2}\log(2 \pi\sigma^2) + \frac{(y - \mu)^2 - c^2}{2\sigma^2}

.. only:: html

  .. math:: \text{IGN_CORR_OERR} = s(f,y) = \frac{1}{2}\log(2 \pi\sigma^2) + \frac{(y - \mu)^2 - c^2}{2\sigma^2}

The expected score for the error-convolved ignorance scoring rule typically differs from the expected score that would be achieved if there were no observation error. The error-corrected score, on the other hand, has the same expectation.

RANK
----

Called "RANK" in ORANK output :numref:`table_ES_header_info_es_out_ORANK`

The rank of an observation, compared to all members of an ensemble forecast, is a measure of dispersion of the forecasts (:ref:`Hamill, 2001 <Hamill-2001>`). When ensemble forecasts possess the same amount of variability as the corresponding observations, then the rank of the observation will follow a discrete uniform distribution. Thus, a rank histogram will be approximately flat.

The rank histogram does not provide information about the accuracy of ensemble forecasts. Further, examination of "rank" only makes sense for ensembles of a fixed size. Thus, if ensemble members are occasionally unavailable, the rank histogram should not be used. The PIT may be used instead.

SPREAD
------

Called "SPREAD" in ECNT output :numref:`table_ES_header_info_es_out_ECNT`

Called "SPREAD" in ORANK output :numref:`table_ES_header_info_es_out_ORANK`

The ensemble spread for a single observation is the standard deviation of the ensemble member forecast values at that location. When verifying against point observations, these values are written to the SPREAD column of the Observation Rank (ORANK) line type. The ensemble spread for a spatial masking region is computed as the square root of the mean of the ensemble variance for all observations falling within that mask. These values are written to the SPREAD column of the Ensemble Continuous Statistics (ECNT) line type.

Note that prior to met-9.0.1, the ensemble spread of a spatial masking region was computed as the average of the spread values within that region. This algorithm was corrected in met-9.0.1 to average the ensemble variance values prior to computing the square root.

MET Verification Measures for Neighborhood Methods
==================================================

The results of the neighborhood verification approaches that are included in the Grid-Stat tool are summarized using a variety of measures. These measures include the Fractions Skill Score (FSS) and the Fractions Brier Score (FBS). MET also computes traditional contingency table statistics for each combination of threshold and neighborhood window size.

The traditional contingency table statistics computed by the Grid-Stat neighborhood tool, and included in the NBRCTS output, are listed below:

* Base Rate (called "BASER" in :numref:`table_GS_format_info_NBRCTS`)

* Mean Forecast (called "FMEAN" in :numref:`table_GS_format_info_NBRCTS`)

* Accuracy (called "ACC" in :numref:`table_GS_format_info_NBRCTS`)

* Frequency Bias (called "FBIAS" in :numref:`table_GS_format_info_NBRCTS`)

* Probability of Detection (called "PODY" in :numref:`table_GS_format_info_NBRCTS`)

* Probability of Detection of the non-event (called "PODN" in :numref:`table_GS_format_info_NBRCTS`)

* Probability of False Detection (called "POFD" in :numref:`table_GS_format_info_NBRCTS`)

* False Alarm Ratio (called "FAR" in :numref:`table_GS_format_info_NBRCTS`)

* Critical Success Index (called "CSI" in :numref:`table_GS_format_info_NBRCTS`)

* Gilbert Skill Score (called "GSS" in :numref:`table_GS_format_info_NBRCTS`)

* Hanssen-Kuipers Discriminant (called "HK" in :numref:`table_GS_format_info_NBRCTS`)

* Heidke Skill Score (called "HSS" in :numref:`table_GS_format_info_NBRCTS`)

* Odds Ratio (called "ODDS" in :numref:`table_GS_format_info_NBRCTS`)

All of these measures are defined in :numref:`categorical variables`.

In addition to these standard statistics, the neighborhood analysis provides additional continuous measures, the Fractions Brier Score and the Fractions Skill Score. For reference, the Asymptotic Fractions Skill Score and Uniform Fractions Skill Score are also calculated. These measures are defined here, but are explained in much greater detail in :ref:`Ebert, 2008 <Ebert-2008>` and :ref:`Roberts and Lean, 2008 <Roberts-2008>`. :ref:`Roberts and Lean, 2008 <Roberts-2008>` also present an application of the methodology.

Fractions Brier Score
---------------------

Called "FBS" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The Fractions Brier Score (FBS) is defined as :math:`\text{FBS} = \frac{1}{N} \sum_N [\langle P_f\rangle_s - \langle P_o\rangle_s]^2`, where N is the number of neighborhoods; :math:`\langle P_{f} \rangle_{s}` is the proportion of grid boxes within a forecast neighborhood where the prescribed threshold was exceeded (i.e., the proportion of grid boxes that have forecast events); and :math:`\langle P_{o}\rangle_{s}` is the proportion of grid boxes within an observed neighborhood where the prescribed threshold was exceeded (i.e., the proportion of grid boxes that have observed events).

Fractions Skill Score
---------------------

Called "FSS" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The Fractions Skill Score (FSS) is defined as

.. math:: \text{FSS} = 1 - \frac{\text{FBS}}{\frac{1}{N} [\sum_N \langle P_f \rangle_s^2 + \sum_N \langle P_o \rangle_s^2 ]} ,

where the denominator represents the worst possible forecast (i.e., with no overlap between forecast and observed events). FSS ranges between 0 and 1, with 0 representing no overlap and 1 representing complete overlap between forecast and observed events, respectively.

Asymptotic Fractions Skill Score
--------------------------------

Called "AFSS" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The Asymptotic Fractions Skill Score (AFSS) is a special case of the Fractions Skill score where the entire domain is used as the single neighborhood. This provides the user with information about the overall frequency bias of forecasts versus observations. The formula is the same as for FSS above, but with N=1 and the neighborhood size equal to the domain.

Uniform Fractions Skill Score
-----------------------------

Called "UFSS" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The Uniform Fractions Skill Score (UFSS) is a reference statistic for the Fractions Skill score based on a uniform distribution of the total observed events across the grid. UFSS represents the FSS that would be obtained at the grid scale from a forecast with a fraction/probability equal to the total observed event proportion at every point. The formula is :math:`UFSS = (1 + f_o)/2` (i.e., halfway between perfect skill and random forecast skill) where :math:`f_o` is the total observed event proportion (i.e., observation rate).

Forecast Rate
-------------

Called "F_RATE" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The overall proportion of grid points with forecast events to total grid points in the domain. The forecast rate will match the observation rate in unbiased forecasts.

Observation Rate
----------------

Called "O_RATE" in NBRCNT output :numref:`table_GS_format_info_NBRCNT`

The overall proportion of grid points with observed events to total grid points in the domain. The forecast rate will match the observation rate in unbiased forecasts. This quantity is sometimes referred to as the base rate.

.. _App_C-distance_maps:

MET Verification Measures for Distance Map Methods
==================================================

The distance map statistics include Baddeley's :math:`\Delta` Metric, a statistic which is a true mathematical metric. The definition of a mathematical metric is included below.

A mathematical metric, :math:`m(A,B)\geq 0`, must have the following three properties:

1. Identity: :math:`m(A,B)=0` if and only if :math:`A = B`.

2. Symmetry: :math:`m(A,B) = m(B,A)`

3. Triangle inequality: :math:`m(A,C) \leq m(A,B) + m(B,C)`

The first establishes that a perfect score is zero and that the only way to obtain a perfect score is if the two sets are identical according to the metric. The second requirement ensures that the order by which the two sets are evaluated will not change the result. The third property ensures that if *C* is closer to *A* than *B* is to *A*, then :math:`m(A,C) < m(A,B)`.

It has been argued in :ref:`Gilleland, 2017 <Gilleland-2017>` that the second property of symmetry is not necessarily an important quality to have for a summary measure for verification purposes because lack of symmetry allows for information about false alarms and misses.

The results of the distance map verification approaches that are included in the Grid-Stat tool are summarized using a variety of measures. These measures include Baddeley's :math:`\Delta` Metric, the Hausdorff Distance, the Mean-error Distance, Pratt's Figure of Merit, and Zhu's Measure. Their equations are listed below.

Baddeley's :math:`\Delta` Metric and Hausdorff Distance
-------------------------------------------------------

Called "BADDELEY" and "HAUSDORFF" in the DMAP
output :numref:`table_GS_format_info_DMAP`

The Baddeley's :math:`\Delta` Metric is given by

.. math:: \Delta_{p,w} (A,B) = [ \frac{1}{N} \sum_{s \in D} | w(d(s,A)) - w(d(s,B))|]^{\frac{1}{P}}

where :math:`d(s,\cdot)` is the distance map for the respective event area, :math:`w(\cdot)` is an optional concave function (i.e., :math:`w( t + u) \leq w(t)+w(u))` that is strictly increasing at zero with :math:`w(t)=0` if and only if :math:`t=0`, *N* is the size of the domain, and *p* is a user chosen parameter for the :math:`L_{p}` norm. The default choice of :math:`p = 2` corresponds to a Euclidean average, :math:`p = 1` is a simple average of the difference in distance maps, and the limiting case of :math:`p= \infty` gives the maximum difference between the two distance maps and is called the Hausdorff distance, denoted as :math:`H(A,B)`, and is the metric that motivated the development of Baddeley's :math:`\Delta` metric. A typical choice, and the only available with MET, for :math:`w(\cdot) \text{ is } w(t)= \min\{t,c\}`, where *c* is a user-chosen constant with :math:`c = \infty` meaning that :math:`w(\cdot)` is not applied. This choice of :math:`w(\cdot)` provides a cutoff for distances beyond the pre-specified amount given by *c*.

In terms of distance maps, Baddeley's :math:`\Delta` is the :math:`L_{p}` norm of the top left panel in :numref:`grid-stat_fig4` provided :math:`c= \infty`. If :math:`0<c< \infty`, then the distance maps in the bottom row of :numref:`grid-stat_fig3` would be replaced by *c* wherever they would otherwise exceed *c* before calculating their absolute differences in the top left panel of :numref:`grid-stat_fig4`.

The range for BADDELEY and HAUSDORFF is 0 to infinity, with a score of 0 indicating a perfect forecast.

Mean-Error Distance
-------------------

Called "MED_FO", "MED_OF", "MED_MIN", "MED_MAX", and "MED_MEAN" in the DMAP output :numref:`table_GS_format_info_DMAP`

The mean-error distance (MED) is given by

.. math:: \text{MED }(A,B) = \frac{1}{n_B} \sum_{s \in B}d(x,A)

where :math:`n_{B}` is the number of non-zero grid points that fall in the event set *B*. That is, it is the average of the distance map for the event set *A* calculated only over those grid points that fall inside the event set *B*. It gives the average shortest-distance from every point in *B* to the nearest point in *A*.

Unlike Baddeley's :math:`\Delta` metric, the MED is not a mathematical metric because it fails the symmetry property. However, if a metric is desired, then any of the following modifications, which are metrics, can be employed instead, and all are available through MET.

.. math:: min \text{MED}(A,B) = min( \text{MED}(A,B),\text{MED}(B,A))

  max \text{MED}(A,B) = max( \text{MED}(A,B), \text{MED}(B,A))

  mean \text{MED}(A,B) = \frac{1}{2}(\text{MED}(A,B) + \text{MED}(B,A))

From the distance map perspective, MED *(A,B)* is the average of the values in :numref:`grid-stat_fig4` (top right), and MED *(B,A)* is the average of the values in :numref:`grid-stat_fig4` (bottom left). Note that the average is only over the circular regions depicted in the figure.

The range for MED is 0 to infinity, with a score of 0 indicating a perfect forecast.

Pratt's Figure of Merit
-----------------------

Called "FOM_FO", "FOM_OF", "FOM_MIN", "FOM_MAX", and "FOM_MEAN" in the DMAP output :numref:`table_GS_format_info_DMAP`

Pratt's Figure of Merit (FOM) is given by

.. math:: \text{FOM }(A,B) = \frac{1}{max(n_A , n_B)} \sum_{s \in B} \frac{1}{1 + \alpha d(s,A)^2 }

where :math:`n_{A} \text{and } n_{B}` are the number of events within event areas *A* and *B*, respectively, :math:`d(s,A)` is the distance map related to the event area *A*, and :math:`\alpha` is a user-defined scaling constant. The default, and usual choice, is :math:`\alpha = \frac{1}{9}` when the distances of the distance map are normalized so that the smallest nonzero distance between grid point neighbors equals one. Clearly, FOM is not a metric because like MED, it is not symmetric. Like MED, MET computes the minimum, maximum, and average of FOM_FO and FOM_OF.

Note that :math:`d(s,A)` in the denominator is summed only over the grid squares falling within the event set *B*. That is, it represents the circular area in the top right panel of :numref:`grid-stat_fig4`.

The range for FOM is 0 to 1, with a score of 1 indicating a perfect forecast.

Zhu's Measure
-------------

Called "ZHU_FO", "ZHU_OF", "ZHU_MIN", "ZHU_MAX", and "ZHU_MEAN" in the DMAP output :numref:`table_GS_format_info_DMAP`

Another measure incorporates the amount of actual overlap between the event sets across the fields in addition to the MED from above and was proposed by Zhu et al. (2011). Their main proposed measure was a comparative forecast performance measure of two competing forecasts against the same observation, which is not included here, but as defined is a true mathematical metric. They also proposed a similar measure of only the forecast against the observation, which is included in MET. It is simply

.. math:: Z(A,B) = \lambda \sqrt{ \frac{1}{N} \sum_{s \in D} (I_F (s) - I_O (s))^2} + (1 - \lambda ) \cdot \text{MED} (A,B)

where MED *(A,B)* is as in the Mean-error distance, *N* is the total number of grid squares as in Baddeley's :math:`\Delta` metric, :math:`I_{F}(s) ((I_{O}(s))` is the binary field derived from the forecast (observation), and :math:`\lambda` is a user-chosen weight. The first term is just the RMSE of the binary forecast and observed fields, so it measures the average amount of overlap of event areas where zero would be a perfect score. It is not a metric because of the MED in the second term. A user might choose different weights depending on whether they want to emphasize the overlap or the MED terms more, but generally equal weight :math:`(\lambda=\frac{1}{2})` is sufficient. In Zhu et al (2011), they actually only consider :math:`Z(F,O)` and not :math:`Z(O,F)`, but both are included in MET for the same reasons as argued with MED. Similar to MED, the average of these two directions (avg Z), as well as the min and max are also provided for convenience.

The range for ZHU is 0 to infinity, with a score of 0 indicating a perfect forecast.

.. _App_C-gbeta:

:math:`G` and :math:`G_\beta`
-----------------------------

Called "G" and "GBETA" in the DMAP output :numref:`table_GS_format_info_DMAP`

See :numref:`grid-stat_gbeta` for a description.

Let :math:`y = {y_1}{y_2}` where :math:`y_1 = n_A + n_B - 2n_{AB}`, and :math:`y_2 = MED(A,B) \cdot n_B + MED(B,A) \cdot n_A`, with the mean-error distance (:math:`MED`) as described above, and where :math:`n_{A}`, :math:`n_{B}`, and :math:`n_{AB}` are the number of events within event areas *A*, *B*, and the intersection of *A* and *B*, respectively.

The :math:`G` performance measure is given by

.. math:: G(A,B) = y^{1/3}

and the :math:`G_\beta` performance measure is given by

.. math:: G_\beta(A,B) = max\{1-\frac{y}{\beta}, 0\}

where :math:`\beta > 0` is a user-chosen parameter with a default value of :math:`n^2 / 2.0` with :math:`n` equal to the number of points in the domain. The square-root of :math:`G` will give units of grid points, where :math:`y^{1/3}` gives units of grid points squared.

The range for :math:`G_\beta` is 0 to 1, with a score of 1 indicating a perfect forecast.

Calculating Percentiles
=======================

Several of the MET tools make use of percentiles in one way or another. Percentiles can be used as part of the internal computations of a tool, or can be written out as elements of some of the standard verification statistics. There are several widely-used conventions for calculating percentiles however, so in this section we describe how percentiles are calculated in MET.

The explanation makes use of the *floor* function. The floor of a real number *x*, denoted :math:`\lfloor x \rfloor`, is defined to be the greatest integer :math:`\leq x`. For example, :math:`\lfloor 3.01 \rfloor = 3, \lfloor 3.99 \rfloor = 3, \lfloor -3.01 \rfloor = -4, \lfloor -3.99 \rfloor = -4`. These examples show that the floor function does *not* simply round its argument to the nearest integer. Note also that :math:`\lfloor x \rfloor = x` if and only if *x* is an integer.

Suppose now that we have a collection of *N* data points :math:`x_i \text{for } i = 0, 1, 2, \ldots, N - 1`. (Note that we're using the C/C++ convention here, where array indices start at zero by default.) We will assume that the data are sorted in increasing (strictly speaking, *nondecreasing*) order, so that :math:`i \leq j \text{ implies } x_i \leq x_j`. Suppose also that we wish to calculate the *t* percentile of the data, where :math:`0 \leq t < 1`. For example, :math:`t = 0.25` for the 25th percentile of the data. Define

.. math:: I = \lfloor (N - 1)t \rfloor

  \Delta = (N - 1)t - I

Then the value *p* of the percentile is

.. math:: p = (1 - \Delta) x_I + \Delta x_{I+1}
