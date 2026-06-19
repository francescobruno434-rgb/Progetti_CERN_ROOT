#ifndef BWUTILS_H
#define BWUTILS_H


#include <TH1.h>

static TF1 *fBGBlastWave_Integrand = NULL;

TF1 *BGBlastWave_SingleFit(TH1 *h, Double_t mass, Double_t normLow, Option_t *opt);
TF1 *BGBlastWave(const Char_t *name, Double_t mass, Double_t beta_max, Double_t temp, Double_t n, Double_t norm, Double_t normLow);
Double_t BGBlastWave_Integrand(const Double_t *x, const Double_t *p);
Double_t BGBlastWave_Func(const Double_t *x, const Double_t *p);

TF1 *BGBlastWave_SingleFit(TH1 *h, Double_t mass, Double_t normLow = 1.e6, Option_t *opt = "") {
  TF1 *f = BGBlastWave(Form("fBGBW_%s", h->GetName()), mass, 0.9, 0.1, 1., 1.e10, normLow);
  h->Fit(f);
  h->Fit(f);
  h->Fit(f, opt);
  return f;
}

TF1 *BGBlastWave(const Char_t *name, Double_t mass, Double_t beta_max = 0.9, Double_t temp = 0.1, Double_t n = 1., Double_t norm = 1.e10, Double_t normLow = 1.e2) {
  TF1 *fBGBlastWave = new TF1(name, BGBlastWave_Func, 0., 20., 5);
  fBGBlastWave->SetParameters(mass, beta_max, temp, n, norm);
  fBGBlastWave->SetParNames("mass", "beta_max", "T", "n", "norm");
  fBGBlastWave->FixParameter(0, mass);
  fBGBlastWave->SetParLimits(1, 0.01, 0.99);
  fBGBlastWave->SetParLimits(2, 0.01, 1.);
  fBGBlastWave->SetParLimits(3, 0.01, 50.);
  fBGBlastWave->SetParLimits(4, normLow, 1.e10);
  return fBGBlastWave;
}

Double_t BGBlastWave_Func(const Double_t *x, const Double_t *p) {
  Double_t pt = x[0];
  Double_t mass = p[0];
  Double_t mt = TMath::Sqrt(pt * pt + mass * mass);
  Double_t beta_max = p[1];
  Double_t temp = p[2];
  Double_t n = p[3];
  Double_t norm = p[4];
  
  if (!fBGBlastWave_Integrand) fBGBlastWave_Integrand = new TF1("fBGBlastWave_Integrand", BGBlastWave_Integrand, 0., 1., 5);
  fBGBlastWave_Integrand->SetParameters(mt, pt, beta_max, temp, n);
  Double_t integral = fBGBlastWave_Integrand->Integral(0., 1., 1.e-6);
  return norm * pt * integral;
}

Double_t BGBlastWave_Integrand(const Double_t *x, const Double_t *p) {
  Double_t r = x[0];
  Double_t mt = p[0];
  Double_t pt = p[1];
  Double_t beta_max = p[2];
  Double_t temp_1 = 1. / p[3];
  Double_t n = p[4];

  Double_t beta = beta_max * TMath::Power(r, n);
  if (beta > 0.9999999999999999) beta = 0.9999999999999999;
  Double_t rho = TMath::ATanH(beta);
  Double_t argI0 = pt * TMath::SinH(rho) * temp_1;
  if (argI0 > 700.) argI0 = 700.;
  Double_t argK1 = mt * TMath::CosH(rho) * temp_1;
  return r * mt * TMath::BesselI0(argI0) * TMath::BesselK1(argK1);
}

#endif
