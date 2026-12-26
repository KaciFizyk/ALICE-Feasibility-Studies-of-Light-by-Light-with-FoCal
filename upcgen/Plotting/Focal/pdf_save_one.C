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

void pdf_save_one(){

	TFile *file1 = TFile::Open("new_output_alice_yy-yy_09-58_superchic.root");
    
    //////////////////////////////////-----DEFAULT-----/////////////////////////////////////
    TH1F *h_invmass = (TH1F*)file1->Get("/Entries_without_showering/Without_Cut/h_invmass");
    TH1F *h_acoplanarity = (TH1F*)file1->Get("/Entries_without_showering/Without_Cut/h_acoplanarity");
    TH1F *h_sc_asymmetry = (TH1F*)file1->Get("/Entries_without_showering/Without_Cut/h_sc_asymmetry");
    
    TH1F *h_deltaphi1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1 = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_invmass1");
    
    TH1F *h_sc_asymmetry2 = (TH1F*)file1->Get("/Entries_without_showering/Second_Cut/h_sc_asymmetry2");
    TH1F *h_invmass2 = (TH1F*)file1->Get("/Entries_without_showering/Second_Cut/h_invmass2");

    
    
    //////////////////////////////////////////////////////////////////////////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // L_exp = 6 nb-1
    double scale = 0.00304956;
	double scale_pions = 1.0/1.25713803/2;
	double scale_electrons = 1.0/0.473037/2;
	
	//poprawki histogramow - correct_hist(#hist_name, #scaling_factor_for_hist, #color_line_for_hist)
	correct_hist(h_deltaphi1, scale, kBlue+1);
    correct_hist(h_acoplanarity1, scale, kBlue+1);
    correct_hist(h_ptsum1, scale, kBlue+1);
    correct_hist(h_sc_asymmetry1, scale, kBlue+1);
    correct_hist(h_vec_asymmetry1, scale, kBlue+1);
	correct_hist(h_invmass1, scale, kBlue+1);
	correct_hist(h_sc_asymmetry, scale, kBlue+1);
	correct_hist(h_sc_asymmetry2, scale, kBlue+1);
	correct_hist(h_invmass, scale, kBlue+1);
	correct_hist(h_invmass2, scale, kBlue+1);
	 
	std::cout << "Liczba przypadków bez ciecia: " << h_invmass->Integral() << std::endl;
	std::cout << "Liczba przypadków pT > 1 GeV: " << h_invmass1->Integral() << std::endl;
	std::cout << "Liczba przypadków pT > 2 GeV: " << h_invmass2->Integral() << std::endl;
	
	//saving to pdf file
	TCanvas *c = new TCanvas("c", "hist", 800, 600);
	//c->SetLogy();
	c->SetTickx();
    c->SetTicky();

    string name_of_file = "histograms_lbl_09-58.pdf"; 

    c->SaveAs((name_of_file + "[").c_str());
	
	h_invmass->Draw();
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	h_acoplanarity->Draw();
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	h_sc_asymmetry->Draw();
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	h_deltaphi1->Draw();
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	h_deltaphi1->Draw();
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	c->SaveAs((name_of_file + "]").c_str());

    delete c;



}

