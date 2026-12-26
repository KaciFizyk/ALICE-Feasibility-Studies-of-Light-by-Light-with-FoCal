/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
double exp_lumi = 6.0; //expected luminosity
const TString histogram_path = "/Entries_without_showering/Without_Cut/h_invmass";
const TString histogram_path_pt1 = "/Entries_without_showering/First_Cut/h_invmass1";
const TString histogram_path_pt2 = "/Entries_without_showering/Second_Cut/h_invmass2";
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
    hist->GetXaxis()->SetRangeUser(1, 5);
    hist->GetYaxis()->SetTitle("Events/0.5");
    hist->SetTitle(0);
    
}
/////////==================================================/////////
/////////================ALICE Text Legend=================/////////
void draw_ALICE_text(){
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.04);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.2, 0.84, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.2, 0.78, "3.2 < #eta^{#gamma1#gamma2} < 5.8");
    TString luminosity_text = Form("L = %.0f nb^{-1}", exp_lumi);
    ALICE_Text.DrawLatexNDC(0.2, 0.73, luminosity_text);
}

void focal(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_ALL.root");
    TFile *file2 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_3.2-5.3.root");
    TFile *file3 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_big_rectangle.root");
    TFile *file4 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_3.4-5.3.root");
    TFile *file5 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_4.3-5.3.root");
    TFile *file6 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_small_rectangle.root");
    
    TH1F *h_invmass_photons_ALL = (TH1F*)file1->Get(histogram_path);
    TH1F *h_invmass_photons_etav1 = (TH1F*)file2->Get(histogram_path);
    TH1F *h_invmass_photons_big_rectangle = (TH1F*)file3->Get(histogram_path);
    TH1F *h_invmass_photons_etav2 = (TH1F*)file4->Get(histogram_path);
    TH1F *h_invmass_photons_etav3 = (TH1F*)file5->Get(histogram_path);
    TH1F *h_invmass_photons_small_rectangle = (TH1F*)file6->Get(histogram_path);

    TH1F *h_invmass_photons_ALLpt1 = (TH1F*)file1->Get(histogram_path_pt1);
    TH1F *h_invmass_photons_etav1pt1 = (TH1F*)file2->Get(histogram_path_pt1);
    TH1F *h_invmass_photons_big_rectanglept1 = (TH1F*)file3->Get(histogram_path_pt1);
    TH1F *h_invmass_photons_etav2pt1 = (TH1F*)file4->Get(histogram_path_pt1);
    TH1F *h_invmass_photons_etav3pt1 = (TH1F*)file5->Get(histogram_path_pt1);
    TH1F *h_invmass_photons_small_rectanglept1 = (TH1F*)file6->Get(histogram_path_pt1);

    TH1F *h_invmass_photons_ALLpt2 = (TH1F*)file1->Get(histogram_path_pt2);
    TH1F *h_invmass_photons_etav1pt2 = (TH1F*)file2->Get(histogram_path_pt2);
    TH1F *h_invmass_photons_big_rectanglept2 = (TH1F*)file3->Get(histogram_path_pt2);
    TH1F *h_invmass_photons_etav2pt2 = (TH1F*)file4->Get(histogram_path_pt2);
    TH1F *h_invmass_photons_etav3pt2 = (TH1F*)file5->Get(histogram_path_pt2);
    TH1F *h_invmass_photons_small_rectanglept2 = (TH1F*)file6->Get(histogram_path_pt2);

    /////////==================================================/////////
    /////////================LUMINOSITY SCALING================/////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // sigma_mc = 216.9168 nb
    
    
    double scale_photons = 216.9168 * exp_lumi / 50000;

	correct_hist(h_invmass_photons_ALL, scale_photons, kBlack);
	correct_hist(h_invmass_photons_etav1, scale_photons, kBlue);
    correct_hist(h_invmass_photons_big_rectangle, scale_photons, kBlue+2);
	correct_hist(h_invmass_photons_etav2, scale_photons, kRed+1);
    correct_hist(h_invmass_photons_etav3, scale_photons, kGreen);
    correct_hist(h_invmass_photons_small_rectangle, scale_photons, kGreen+2);

    correct_hist(h_invmass_photons_ALLpt1, scale_photons, kBlack);
	correct_hist(h_invmass_photons_etav1pt1, scale_photons, kBlue);
    correct_hist(h_invmass_photons_big_rectanglept1, scale_photons, kBlue+2);
	correct_hist(h_invmass_photons_etav2pt1, scale_photons, kRed+1);
    correct_hist(h_invmass_photons_etav3pt1, scale_photons, kGreen);
    correct_hist(h_invmass_photons_small_rectanglept1, scale_photons, kGreen+2);

    correct_hist(h_invmass_photons_ALLpt2, scale_photons, kBlack);
	correct_hist(h_invmass_photons_etav1pt2, scale_photons, kBlue);
    correct_hist(h_invmass_photons_big_rectanglept2, scale_photons, kBlue+2);
	correct_hist(h_invmass_photons_etav2pt2, scale_photons, kRed+1);
    correct_hist(h_invmass_photons_etav3pt2, scale_photons, kGreen);
    correct_hist(h_invmass_photons_small_rectanglept2, scale_photons, kGreen+2);

	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
	TCanvas *c = new TCanvas("c", "hist", 800, 600);
	c->SetLogy();

	TString file_name = Form("focal_%.0fL_wrectangle.pdf", exp_lumi); // name of png output file
	
    TLine *line2GeV = new TLine(2, 0, 2, 100000);
    TLine *line4GeV = new TLine(4, 0, 4, 100);
    line2GeV->SetLineColor(kRed);
    line2GeV->SetLineStyle(2);
    line2GeV->SetLineWidth(3);
    line4GeV->SetLineColor(kRed);
    line4GeV->SetLineStyle(2);
    line4GeV->SetLineWidth(3);

	h_invmass_photons_ALL->Draw();
    h_invmass_photons_big_rectangle->Draw("same");
	h_invmass_photons_etav2->Draw("same");
    h_invmass_photons_small_rectangle->Draw("same");
    // line2GeV->Draw();
    // line4GeV->Draw();

	auto leg = new TLegend(0.48, 0.45, 0.7, 0.7);
    leg->AddEntry(h_invmass_photons_ALL,"#gamma#gamma#rightarrow#gamma#gamma");
    leg->AddEntry(h_invmass_photons_big_rectangle,"|y^{#gamma1,#gamma2}| < 50.5 cm, #eta^{#gamma1,#gamma2} < 5.3");
    leg->AddEntry(h_invmass_photons_etav2,"3.4 < #eta^{#gamma1,#gamma2} < 5.3");
    leg->AddEntry(h_invmass_photons_small_rectangle,"|y^{#gamma1,#gamma2}| < 31.2 cm, #eta^{#gamma1,#gamma2} < 5.3");
    
    leg->SetFillColor(10);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.04);
    leg->Draw();
    
	draw_ALICE_text();
	
	c->SaveAs(file_name);
	c->Clear();

    delete c;

	std::cout << "Expected luminosity: " << exp_lumi << "/nb" << std::endl;
    std::cout << "\n====== Invariant Mass > 1 GeV ======" << std::endl;
	std::cout << "Liczba przypadków ALL: " << h_invmass_photons_ALL->Integral() << std::endl;
	std::cout << "Liczba przypadków 3.2 < eta < 5.3: " << h_invmass_photons_etav1->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 50.5 cm: " << h_invmass_photons_big_rectangle->Integral() << std::endl;
	std::cout << "Liczba przypadków 3.4 < eta < 5.3: " << h_invmass_photons_etav2->Integral() << std::endl;
    std::cout << "Liczba przypadków 4.3 < eta < 5.3: " << h_invmass_photons_etav3->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 31.2 cm: " << h_invmass_photons_small_rectangle->Integral() << std::endl;

    std::cout << "\n====== Invariant Mass > 2 GeV ======" << std::endl;
	std::cout << "Liczba przypadków ALL: " << h_invmass_photons_ALLpt1->Integral() << std::endl;
    std::cout << "Liczba przypadków 3.2 < eta < 5.3: " << h_invmass_photons_etav1pt1->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 50.5 cm: " << h_invmass_photons_big_rectanglept1->Integral() << std::endl;
    std::cout << "Liczba przypadków 3.4 < eta < 5.3: " << h_invmass_photons_etav2pt1->Integral() << std::endl;
	std::cout << "Liczba przypadków 4.3 < eta < 5.3: " << h_invmass_photons_etav3pt1->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 31.2 cm: " << h_invmass_photons_small_rectanglept1->Integral() << std::endl;

    std::cout << "\n====== Invariant Mass > 4 GeV ======" << std::endl;
    std::cout << "Liczba przypadków ALL: " << h_invmass_photons_ALLpt2->Integral() << std::endl;
    std::cout << "Liczba przypadków 3.2 < eta < 5.3: " << h_invmass_photons_etav1pt2->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 50.5 cm: " << h_invmass_photons_big_rectanglept2->Integral() << std::endl;
	std::cout << "Liczba przypadków 3.4 < eta < 5.3: " << h_invmass_photons_etav2pt2->Integral() << std::endl;
    std::cout << "Liczba przypadków 4.3 < eta < 5.3: " << h_invmass_photons_etav3pt2->Integral() << std::endl;
    std::cout << "Liczba przypadków w prostokacie |y| < 31.2 cm: " << h_invmass_photons_small_rectanglept2->Integral() << std::endl;
}

