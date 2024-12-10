/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
double exp_lumi = 6; //expected luminosity
const TString histogram_path = "/Entries_without_showering/Without_Cut/h_invmass"; //path inside root file
/////////==================================================/////////

/////////==================================================/////////
/////////=========Enhancing and scaling histograms=========/////////
void correct_hist(TH1F *hist, float scale_factor, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(2);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->GetXaxis()->CenterTitle(true);
    hist->GetYaxis()->CenterTitle(true);
    hist->GetXaxis()->SetLabelSize(0.04);
    hist->GetYaxis()->SetLabelSize(0.04);
    hist->GetXaxis()->SetTitleOffset(1.25);
    hist->GetYaxis()->SetTitleOffset(1.35);
    hist->Rebin(4);
    
    hist->Scale(scale_factor);
    double factor_err = TMath::Sqrt(1. / scale_factor);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) { 
        double originalError = hist->GetBinError(i);
        hist->SetBinError(i, originalError * factor_err);
    }
    //hist->Sumw2(0);
    hist->SetMinimum(1);
    hist->SetMaximum(10000);
    hist->GetXaxis()->SetRangeUser(0.5, 15.5);
    hist->GetYaxis()->SetTitle("Events/0.5");
    hist->SetTitle(0);
    
}
/////////==================================================/////////
/////////================ALICE Text Legend=================/////////
void draw_ALICE_text(){
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.04);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.25, 0.84, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.25,0.78, "|#eta^{#gamma1}| < 0.9,   3.2 < #eta^{#gamma2} < 5.8");
    TString luminosity_text = Form("L = %.0f nb^{-1}", exp_lumi);
    ALICE_Text.DrawLatexNDC(0.25, 0.73, luminosity_text);
}

void barfoc(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("/home/kzajac/analysis_lbl/part2/Outputs/barfoc/new_output_alice_barfoc_ALL.root");
    TFile *file2 = TFile::Open("/home/kzajac/analysis_lbl/part2/Outputs/barfoc/new_output_alice_barfoc_PHOS.root");
    TFile *file3 = TFile::Open("/home/kzajac/analysis_lbl/part2/Outputs/barfoc/new_output_alice_barfoc_EMCAL.root");
	TFile *file4 = TFile::Open("/home/kzajac/analysis_lbl/part2/Outputs/barfoc/new_output_alice_barfoc_PCM95.root");
    
    TH1F *h_invmass_photons_ALL = (TH1F*)file1->Get(histogram_path);
    TH1F *h_invmass_photons_PHOS = (TH1F*)file2->Get(histogram_path);
    TH1F *h_invmass_photons_EMCAL = (TH1F*)file3->Get(histogram_path);
    TH1F *h_invmass_photons_PCM95 = (TH1F*)file4->Get(histogram_path);
    
    /////////==================================================/////////
    /////////================LUMINOSITY SCALING================/////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // sigma_mc = 82.02433 nb
    // For Focal + Barrel - 6 nb-1: 0.049214598
    // For Focal + Barrel - 4.5 nb-1: 0.0369109485
    // For Focal + Barrel - 3 nb-1: 0.024607299
    
    
    double scale_photons = 82.02433* exp_lumi / 10000;

	correct_hist(h_invmass_photons_ALL, scale_photons, kBlack);
	//correct_hist(h_invmass_photons_PHOS, scale_photons, kGreen+1);
	correct_hist(h_invmass_photons_EMCAL, scale_photons, kRed+1);
	correct_hist(h_invmass_photons_PCM95, scale_photons, kBlue+1);

	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
	TCanvas *c = new TCanvas("c", "hist", 800, 600);
	c->SetLogy();

	TString file_name = Form("focal_barrel_%.0fL.png", exp_lumi); // name of png output file
	
	h_invmass_photons_ALL->Draw();
	//h_invmass_photons_PHOS->Draw("same");
	h_invmass_photons_EMCAL->Draw("same");
	h_invmass_photons_PCM95->Draw("same");

	auto leg = new TLegend(0.60, 0.54, 0.8, 0.8);
    leg->AddEntry(h_invmass_photons_ALL,"#gamma#gamma#rightarrow#gamma#gamma");
    //leg->AddEntry(h_invmass_photons_PHOS, "PHS+FoCal");
    leg->AddEntry(h_invmass_photons_EMCAL, "EMC+FoCal");
    //leg->AddEntry(h_invmass_photons_PCM95,"PCM(5%)+FoCal");
    
    leg->SetFillColor(10);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.04);
    leg->Draw();
    
	draw_ALICE_text();
	
	c->SaveAs(file_name);
	c->Clear();

    delete c;

	std::cout << "Expected luminosity: " << exp_lumi << "/nb" << std::endl;
	std::cout << "Liczba przypadków ALL: " << h_invmass_photons_ALL->Integral() << std::endl;
	std::cout << "Liczba przypadków PCM95: " << h_invmass_photons_PCM95->Integral() << std::endl;
	std::cout << "Liczba przypadków EMCAL: " << h_invmass_photons_EMCAL->Integral() << std::endl;
	//std::cout << "Liczba przypadków PHOS: " << h_invmass_photons_PHOS->Integral() << std::endl;

}

