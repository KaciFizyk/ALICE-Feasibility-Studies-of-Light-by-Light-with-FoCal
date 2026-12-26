/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
double exp_lumi = 13.0; //expected luminosity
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
    //hist->Rebin(4);
    
    hist->Scale(scale_factor);
    double factor_err = TMath::Sqrt(1. / scale_factor);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) { 
        double originalError = hist->GetBinError(i);
        hist->SetBinError(i, originalError * factor_err);
    }
    //hist->Sumw2(0);
    hist->SetMinimum(1);
    hist->SetMaximum(100000);
    hist->GetXaxis()->SetRangeUser(0.5, 10.5);
    hist->GetYaxis()->SetTitle("Events/2");
    hist->SetTitle(0);
    
}
/////////==================================================/////////
/////////================ALICE Text Legend=================/////////
void draw_ALICE_text(){
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.04);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.25, 0.84, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.25,0.78, "|#eta^{#gamma#gamma}| < 0.9,");
    TString luminosity_text = Form("L = %.0f nb^{-1}", exp_lumi);
    ALICE_Text.DrawLatexNDC(0.25, 0.73, luminosity_text);
}

void barrel(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_ALL.root");
    TFile *file2 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_PHOS.root");
    TFile *file3 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_EMCAL.root");
	TFile *file4 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_PCM95.root");
    TFile *file5 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_EMCALPHOS.root");
    TFile *file6 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_PCMEMCAL.root");
    TFile *file7 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_PCMPHOS.root");
	TFile *file8 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/barrel/new_output_alice_barrel_EMCALtrig.root");
    
    TH1F *h_invmass_photons_ALL = (TH1F*)file1->Get(histogram_path);
    TH1F *h_invmass_photons_PHOS = (TH1F*)file2->Get(histogram_path);
    TH1F *h_invmass_photons_EMCAL = (TH1F*)file3->Get(histogram_path);
    TH1F *h_invmass_photons_PCM95 = (TH1F*)file4->Get(histogram_path);
    TH1F *h_invmass_photons_EMCALPHOS = (TH1F*)file5->Get(histogram_path);
    TH1F *h_invmass_photons_PCMEMCAL = (TH1F*)file6->Get(histogram_path);
    TH1F *h_invmass_photons_PCMPHOS = (TH1F*)file7->Get(histogram_path);
    TH1F *h_invmass_photons_EMCALtrig = (TH1F*)file8->Get(histogram_path);

    /////////==================================================/////////
    /////////================LUMINOSITY SCALING================/////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // sigma_mc = 2332.226 nb
    // For Focal + Barrel - 13 nb-1: 0.6063876
    // For Focal + Barrel - 10 nb-1: 0.466452
    // For Focal + Barrel - 3 nb-1: 0.1399356
    
    
    double scale_photons = 2332.226* exp_lumi / 50000;
    double scale_photons_PHOS = 2332.226* 3.0 / 50000;

	correct_hist(h_invmass_photons_ALL, scale_photons, kBlack);
	correct_hist(h_invmass_photons_PHOS, scale_photons_PHOS, kGreen+1);
	correct_hist(h_invmass_photons_EMCAL, scale_photons, kRed+1);
	correct_hist(h_invmass_photons_PCM95, scale_photons, kBlue+1);
    correct_hist(h_invmass_photons_EMCALPHOS, scale_photons_PHOS, kOrange+1);
	correct_hist(h_invmass_photons_PCMEMCAL, scale_photons, kGreen+1);
	correct_hist(h_invmass_photons_PCMPHOS, scale_photons_PHOS, kCyan+1);
	correct_hist(h_invmass_photons_EMCALtrig, scale_photons, kMagenta);

	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
	TCanvas *c = new TCanvas("c", "hist", 800, 600);
	c->SetLogy();

	TString file_name = Form("superchic_barrel_%.0fL.pdf", exp_lumi); // name of png output file
	
	h_invmass_photons_ALL->Draw();
	h_invmass_photons_EMCAL->Draw("same");
	h_invmass_photons_PCM95->Draw("same");
    h_invmass_photons_EMCALPHOS->Draw("same");
	h_invmass_photons_PCMEMCAL->Draw("same");
	h_invmass_photons_PCMPHOS->Draw("same");
	h_invmass_photons_EMCALtrig->Draw("same");

	auto leg = new TLegend(0.60, 0.54, 0.8, 0.8);
    leg->AddEntry(h_invmass_photons_ALL,"#gamma#gamma#rightarrow#gamma#gamma");
    leg->AddEntry(h_invmass_photons_EMCAL, "EMC+EMC");
    leg->AddEntry(h_invmass_photons_EMCALPHOS,"EMC+PHS");
    leg->AddEntry(h_invmass_photons_PCM95,"PCM+PCM (5%)");
    leg->AddEntry(h_invmass_photons_PCMEMCAL, "PCM(5%)+EMC");
    leg->AddEntry(h_invmass_photons_PCMPHOS, "PCM(5%)+PHS");
    leg->AddEntry(h_invmass_photons_EMCALtrig,"EMCtrig+EMC");
    
    leg->SetFillColor(10);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.04);
    leg->Draw();
    
	draw_ALICE_text();
	
	c->SaveAs(file_name);
	c->Clear();

    delete c;

	std::cout << "Expected luminosity: " << exp_lumi << "/nb" << std::endl;
	std::cout << "Liczba przypadków ALL: " << h_invmass_photons_ALL->Integral() << " + niewidoczne: " << h_invmass_photons_ALL->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków PCM: " << h_invmass_photons_PCM95->Integral() << " + niewidoczne: " << h_invmass_photons_PCM95->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków EMCAL: " << h_invmass_photons_EMCAL->Integral() << " + niewidoczne: " << h_invmass_photons_EMCAL->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków PHOS: " << h_invmass_photons_PHOS->Integral() << " + niewidoczne: " << h_invmass_photons_PHOS->GetEntries()*scale_photons << std::endl;
    std::cout << "Liczba przypadków EMCAL+PHOS: " << h_invmass_photons_EMCALPHOS->Integral() << " + niewidoczne: " << h_invmass_photons_EMCALPHOS->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków PCM+EMCAL: " << h_invmass_photons_PCMEMCAL->Integral() << " + niewidoczne: " << h_invmass_photons_PCMEMCAL->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków PCM+PHOS: " << h_invmass_photons_PCMPHOS->Integral() << " + niewidoczne: " << h_invmass_photons_PCMPHOS->GetEntries()*scale_photons << std::endl;
	std::cout << "Liczba przypadków EMCALtrigger: " << h_invmass_photons_EMCALtrig->Integral() << " + niewidoczne: " << h_invmass_photons_EMCALtrig->GetEntries()*scale_photons << std::endl;

}

