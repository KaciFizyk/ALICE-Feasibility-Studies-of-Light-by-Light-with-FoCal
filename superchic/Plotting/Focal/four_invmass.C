void enhance_hist(TH1F *hist, Color_t color) {
    hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(2);
    hist->GetXaxis()->CenterTitle(true);
    hist->GetYaxis()->CenterTitle(true);
    hist->GetXaxis()->SetLabelSize(0.04);
    hist->GetYaxis()->SetLabelSize(0.04);
    hist->GetXaxis()->SetTitleOffset(1.25);
    hist->GetYaxis()->SetTitleOffset(1.35);
}

void scale_hist(TH1F *hist, float scale_factor) {
    hist->Scale(scale_factor);  //wczesniej nie skalowalem bledow - teraz skaluje jako pierwiastek z odwrotnosci skali
    double factor_err = TMath::Sqrt(1. / scale_factor);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) { 
        double originalError = hist->GetBinError(i);
        hist->SetBinError(i, originalError * factor_err);
    }
    hist->Sumw2(0);
}

void draw_ALICE_text(double pt) {
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.04);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.4, 0.83, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.5,0.78, "ALICE cuts");
    ALICE_Text.DrawLatexNDC(0.49, 0.74, "3.4 < #it{#eta}_{#gamma} < 5.3");
    ALICE_Text.DrawLatexNDC(0.47, 0.67, Form("p^{#gamma1}_{T} , p^{#gamma2}_{T} > %.1f GeV", pt));
}

void four_invmass(){

	TFile *file1 = TFile::Open("new_output_photons_upc.root");
    TFile *file2 = TFile::Open("new_output_pions_upc.root");
	TFile *file4 = TFile::Open("new_output_photons_upc_As0025.root");
  	TFile *file5 = TFile::Open("new_output_pions_upc_As0025.root");
    
    TH1F *h_invmass1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_invmass1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_invmass1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_invmass1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_invmass1");
    
    double scale_photons = 1.0/12.025012/2;
	double scale_pions = 1.0/1.25713803/2;
	
	scale_hist(h_invmass1_photons_default, scale_photons);
    scale_hist(h_invmass1_pions_default, scale_pions);
    scale_hist(h_invmass1_photons_cut, scale_photons);
    scale_hist(h_invmass1_pions_cut, scale_pions);
    
    // Zabawa w kolorki
    enhance_hist(h_invmass1_pions_default, kGreen+3);
    enhance_hist(h_invmass1_photons_default, kBlue+1);
    enhance_hist(h_invmass1_pions_cut, kGreen+4);
    enhance_hist(h_invmass1_photons_cut, kViolet+3);
    
    h_invmass1_pions_default->SetFillColorAlpha(kGreen, 0.3);
    h_invmass1_pions_default->SetFillStyle(3001);
    
    h_invmass1_photons_default->SetFillColorAlpha(kAzure, 0.3);
    h_invmass1_photons_default->SetFillStyle(3001);
    
    h_invmass1_pions_cut->SetFillColorAlpha(kTeal+4, 1);
    h_invmass1_pions_cut->SetFillStyle(3001);
    
    h_invmass1_photons_cut->SetFillColorAlpha(kViolet-5, 0.7);
    h_invmass1_photons_cut->SetFillStyle(3001);
    
    // Rysowanie w Canvas histogramow
    TCanvas *c2 = new TCanvas("c2",  "Inv mass four", 800, 600);
    c2->SetTickx();
    c2->SetTicky();
    
    h_invmass1_pions_default->Draw("");
    h_invmass1_photons_default->Draw("same");
    h_invmass1_photons_cut->Draw("same");
    h_invmass1_pions_cut->Draw("same");
    
    TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9);
	legend->AddEntry(h_invmass1_pions_default, "#pi^{0}#pi^{0}, any A_{s}", "f");
	legend->AddEntry(h_invmass1_photons_default, "#gamma#gamma, any A_{s}", "f");
	legend->AddEntry(h_invmass1_pions_cut, "#pi^{0}#pi^{0}, A_{s} < 0.025", "f");
	legend->AddEntry(h_invmass1_photons_cut, "#gamma#gamma, A_{s} < 0.025", "f");
	legend->Draw();
    
    // Policzenie efficiency - N_after_cuts / N_before_cuts
    double n_photons_before = h_invmass1_photons_default->Integral();
    double n_pions_before = h_invmass1_pions_default->Integral();
    double n_photons_after = h_invmass1_photons_cut->Integral();
    double n_pions_after = h_invmass1_pions_cut->Integral();
    
    TLatex latex;
    latex.SetTextSize(0.033);
    latex.SetTextFont(52);
    latex.DrawLatexNDC(0.62, 0.55, Form("Photons efficiency: %.3f", n_photons_after/n_photons_before));
    latex.DrawLatexNDC(0.62, 0.50, Form("Pions efficiency: %.3f", n_pions_after/n_pions_before));
    
    // Narysowanie tekstu ALICE
    draw_ALICE_text(1.0);
}
