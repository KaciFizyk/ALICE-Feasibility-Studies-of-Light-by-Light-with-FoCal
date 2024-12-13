/////////==================================================/////////
/////////=========== Choose process to analyse ============/////////
/////////==================================================/////////
/////////======= 59 - gamma_gamma->gamma_gamma ============/////////
/////////======= 56 - gamma_gamma->electron_positron ======/////////
/////////==================================================/////////
int process = 59;
/////////==================================================/////////
/////////=========== Output File Path and Name ============/////////
/////////==================================================/////////
TString directory = "/home/kzajac/ALICE/superchic/Outputs/barrel/";
TString output_filename = "new_output_alice_barrel_ALL_TESCIOR.root";
/////////==================================================/////////

void analysis_barrel(){ //main macro

    TFile *file = TFile::Open("/home/kzajac/ALICE/superchic/Inputs/output_alice_barrel.root"); // opens root file
    
    TTree *tree = (TTree*)file->Get("Tree");
    
    std::vector <double_t> *px = nullptr;
    std::vector <double_t> *py = nullptr;
    std::vector <double_t> *pz = nullptr;
    std::vector <double_t> *E = nullptr;
    tree->SetBranchAddress("px", &px);
    tree->SetBranchAddress("py", &py);
    tree->SetBranchAddress("pz", &pz);
    tree->SetBranchAddress("E", &E);
    
    std::vector <int> *pdg = nullptr;
    std::vector <int> *mother1 = nullptr;
    std::vector <int> *mother2 = nullptr;
    std::vector <int> *isfinal = nullptr;
    int eventsize;
    tree->SetBranchAddress("pdg", &pdg);
    tree->SetBranchAddress("mother1", &mother1);
    tree->SetBranchAddress("mother2", &mother2);
    tree->SetBranchAddress("isfinal", &isfinal);
    tree->SetBranchAddress("eventsize", &eventsize);


    TLorentzVector p1, p2;
    
    int total_events = tree->GetEntries();


    TH1F *h_pt = new TH1F("h_pt", "Transverse Momentum; #it{p}_{T} (GeV/c); Events", 50, 0, 15);
    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_phi = new TH1F("h_phi", "Azimuthal Angle; #it{#phi}; Events", 50, -1, 7);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; #it{y}; Events", 50, -1, 6);
    TH1F *h_eventsize = new TH1F("h_eventsize", "Event Size; Size of event; Events", 50, 0, 30);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Acoplanarity; 1-|#Delta #phi / #pi|; Events", 50, 0, 0.12);
    TH1F *h_invmass = new TH1F("h_invmass", "Invariant Mass Distribution; M_{#gamma#gamma} (GeV/c^{2}); Events", 50, 0, 40);
    TH1F *h_deltaphi = new TH1F("h_deltaphi", "#it{#Delta #phi} between two particles; #Delta #phi; Events", 50, 2.7, 3.2);
    TH1F *h_ptsum = new TH1F("h_ptsum", "Transverse Momentum for system of two particles; #it{p_{T}} (GeV/c); Events", 50, 0, 0.3);

    TH1F *h_ptmore = new TH1F("h_ptmore", "Transverse Momentum - more energetic particle; #it{p}_{T} (GeV/c); Events", 50, 0, 15);
    TH1F *h_etamore = new TH1F("h_etamore", "Pseudorapidity - more energetic particle; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_phimore = new TH1F("h_phimore", "Azimuthal Angle - more energetic particle; #it{#phi}; Events", 50, -4, 4);
    TH1F *h_ptless = new TH1F("h_ptless", "Transverse Momentum - less energetic particle; #it{p}_{T} (GeV/c); Events", 50, 0, 15);
    TH1F *h_etaless = new TH1F("h_etaless", "Pseudorapidity - less energetic particle; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_philess = new TH1F("h_philess", "Azimuthal Angle - less energetic particle; #it{#phi}; Events", 50, -4, 4);

    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry; A_{s}; Events", 50, -0.05, 0.25);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry; A_{v}; Events", 50, 0, 500);

    TH2F *h_PtvsM = new TH2F("h_PtvsM", "Transverse Momentum vs Invariant Mass; M_{#gamma#gamma}; #it{p_{T}}; Events", 50,1, 6, 50, 0, 0.15);
    TH2F *h_AsvsM = new TH2F("h_AsvsM", "Scalar Asymmetry vs Invariant Mass; M_{#gamma#gamma}; A_{s}; Events", 50,1, 6, 50, 0, 0.1);
    TH2F *h_AvvsM = new TH2F("h_AvvsM", "Vector Asymmetry vs Invariant Mass; M_{#gamma#gamma}; A_{v}; Events", 50,1, 6, 50, 0, 500);
    TH2F *h_AcovsM = new TH2F("h_AcovsM", "Acoplanarity vs Invariant Mass; M_{#gamma#gamma}; 1-|#Delta #phi / #pi|; Events", 50, 1, 6, 50, 0, 0.05);

    TH1F *h_cutflow = new TH1F("h_cutflow", "Cutflow; Cuts; Events", 6, 0, 6);
    h_cutflow->GetXaxis()->SetBinLabel(1,"All");
    h_cutflow->GetXaxis()->SetBinLabel(2,"Without showering");
    h_cutflow->GetXaxis()->SetBinLabel(3,"Detector fid. reg.");
    h_cutflow->GetXaxis()->SetBinLabel(4,"pT > 1 GeV");
    h_cutflow->GetXaxis()->SetBinLabel(5,"pT > 2 GeV");

    // First Cut -> Both particles p_T > 1 GeV
    TH1F *h_pt1 = new TH1F("h_pt1", "Transverse Momentum; #it{p_{T}} (GeV/c); Events", 50, 0, 15);
    TH1F *h_eta1 = new TH1F("h_eta1", "Pseudorapidity ; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_phi1 = new TH1F("h_phi1", "Azimuthal Angle; #it{#phi}; Events", 50, -1, 7);
    TH1F *h_rapidity1 = new TH1F("h_rapidity1", "Rapidity; #it{y}; Events", 50, -1, 6);
    TH1F *h_acoplanarity1 = new TH1F("h_acoplanarity1", "Acoplanarity ; 1-|#Delta #phi / #pi|; Events", 50, 0, 0.06);
    TH1F *h_invmass1 = new TH1F("h_invmass1", "Invariant Mass; M_{#gamma#gamma} (GeV/c^{2}); Events", 50, 0, 50);
    TH1F *h_deltaphi1 = new TH1F("h_deltaphi1", "#Delta #phi between two particles ; #Delta #phi; Events", 50, 2.9, 3.2);
    TH1F *h_ptsum1 = new TH1F("h_ptsum1", "Transverse Momentum for system of two particles ; #it{p_{T}} (GeV/c); Events", 50, 0, 0.3);
    TH1F *h_sc_asymmetry1 = new TH1F("h_sc_asymmetry1", "Scalar Asymmetry; A_{s}; Events", 50, 0, 0.15);
    TH1F *h_vec_asymmetry1 = new TH1F("h_vec_asymmetry1", "Vector Asymmetry; A_{v}; Events", 50, 0, 500);

    // Second Cut -> Both particles p_T > 2 GeV
    TH1F *h_pt2 = new TH1F("h_pt2", "Transverse Momentum ; #it{p_{T}} (GeV/c); Events", 50, 0, 15);
    TH1F *h_eta2 = new TH1F("h_eta2", "Pseudorapidity ; it{#eta}; Events", 50, -1, 6);
    TH1F *h_phi2 = new TH1F("h_phi2", "Azimuthal Angle ; it{#phi}; Events", 50, -1, 7);
    TH1F *h_rapidity2 = new TH1F("h_rapidity2", "Rapidity; #it{y}; Events", 50, -1, 6);
    TH1F *h_acoplanarity2 = new TH1F("h_acoplanarity2", "Acoplanarity ; 1-|#Delta #phi / #pi|; Events", 50, -0.005, 0.035);
    TH1F *h_invmass2 = new TH1F("h_invmass2", "Invariant Mass ; M_{#gamma#gamma} (GeV/c^{2}); Events", 50, 0, 50);
    TH1F *h_deltaphi2 = new TH1F("h_deltaphi2", "#Delta #phi between two particles; #Delta #phi; Events", 50, 3.06, 3.16);
    TH1F *h_ptsum2 = new TH1F("h_ptsum2", "Transverse Momentum for system of two particles ; #it{p_{T}} (GeV/c); Events", 50, 0, 0.3);
    TH1F *h_sc_asymmetry2 = new TH1F("h_sc_asymmetry2", "Scalar Asymmetry ; A_{s}; Events", 50, 0, 0.1);
    TH1F *h_vec_asymmetry2 = new TH1F("h_vec_asymmetry2", "Vector Asymmetry ; A_{v}; Events", 50, 0, 500);
    
    
    //////// ======== MAIN LOOP ======== /////////

    std::cout << "Generation over loop ..." << std::endl;
	
            
    for (int i = 0; i < total_events; i++){

        tree->GetEntry(i);
        
        std::vector<int> particles_indexes;
        
        h_cutflow->Fill(0); // All
        
        if (eventsize != 7) {continue;} // Rejecting showering events

        cout << "Event: " << i+1 << endl;

        h_cutflow->Fill(1); // Without showering
        
        for (int j = 0; j < px->size(); j++){

            if (process == 59){
                if ((*pdg)[j] == 22 && (*isfinal)[j] == 1){

                    particles_indexes.push_back(j);
                    h_eventsize->Fill(eventsize);
                }
            }
            else if (process == 56){
                if (((*pdg)[j] == 11 or (*pdg)[j] == -11) && (*isfinal)[j] == 1){

                    particles_indexes.push_back(j);
                    h_eventsize->Fill(eventsize);
                }
            }
        }

        
        if (particles_indexes.size() == 2){
            
            
            int index_1 = particles_indexes.at(0);
            int index_2 = particles_indexes.at(1);
            p1.SetPxPyPzE(px->at(index_1), py->at(index_1), pz->at(index_1), E->at(index_1));
            p2.SetPxPyPzE(px->at(index_2), py->at(index_2), pz->at(index_2), E->at(index_2));
            
            double_t pt1 = p1.Pt();
            double_t pt2 = p2.Pt();
            
			double_t eta1 = p1.Eta();
            double_t eta2 = p2.Eta();

            double_t phi1 = p1.Phi() + TMath::Pi();
            double_t phi2 = p2.Phi() + TMath::Pi();
             
            double_t rapidity1 = p1.Rapidity();
			double_t rapidity2 = p2.Rapidity();
            
            double_t delta_phi = TMath::Abs(phi1 - phi2);
            if (delta_phi > TMath::Pi()){delta_phi = 2 * TMath::Pi() - delta_phi;}
            double_t acoplanarity = 1 - delta_phi / TMath::Pi();
            
            double_t invmass = (p1 + p2).M();
            
            TVector2 pt_sum(px->at(index_1) + px->at(index_2), py->at(index_1) + py->at(index_2));
            double_t pt_2y = pt_sum.Mod();
            
            double_t scalar_asymmetry = TMath::Abs((TMath::Abs(pt1) - TMath::Abs(pt2)) / (TMath::Abs(pt1) + TMath::Abs(pt2)));
            double_t vector_asymmetry = TMath::Abs(TMath::Abs(pt1 + pt2)) / (TMath::Abs(pt1 - pt2));
            
            double_t e1 = p1.E();
            double_t e2 = p2.E();
            
            double_t radian = 57.295779;
             
            //PCM
            // if (
            // rand() / (float)RAND_MAX >= 0.95 
            // and 	
            // 	((eta1 > -0.9 && eta1 < 0.9) and (pt1 > 0.7)
            // and
           	// 	(eta2 > -0.9 && eta2 < 0.9) and (pt2 > 0.7))
            // )
            // {
            
            // EMCAL
            // if (
            // 	(
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 0.5) 
            // and
            // 	(
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 0.5)
            // ){ 
            
            
            //PHOS
            // if (
            // 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	) 
            // and	
            // 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	) 
           	// ) {
            
            

            // PCM + EMCAL
            // if (
            // (	
            // 	((eta1 > -0.9 && eta1 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt1 > 0.7))
            // and
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	) and (pt2 > 0.5))
            // )
            // or
            // (
            // 	((eta2 > -0.9 && eta2 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt2 > 0.7))
            // and
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	) and (pt1 > 0.5))
            // )
            
            // )
            // {
            
            
            // PCM + PHOS
            // if (
            // (	
            // 	((eta1 > -0.9 && eta1 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt1 > 0.7))
            // and
           	// 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	)
            // )
            // or
            // (	
            // 	((eta2 > -0.9 && eta2 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt2 > 0.7))
            // and
           	// 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	)
            // )
            // ){
            
            
            // EMCAL + PHOS
            // if (
            // (	
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	) and (pt2 > 0.5))
            // and
           	// 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	)
            // )
            // or	
            // (	
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	) and (pt1 > 0.5))
            // and
           	// 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	)
            // )
            // ){
            
            
            // EMCAL trig + EMCAL
            // if (
           	// ((
            // 	(
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 2.5) )
            // and
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 0.5))
            // )
            // or
            // (
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 2.5) )
            // and
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 0.5))
            // )
            // ){ 
            
            
            h_cutflow->Fill(2); // Detector fiducial region
			
            h_pt->Fill(pt1);
            h_pt->Fill(pt2);
            
            h_eta->Fill(eta1);
            h_eta->Fill(eta2);
            
            h_rapidity->Fill(rapidity1);
            h_rapidity->Fill(rapidity2);
  
            h_phi->Fill(phi1);
            h_phi->Fill(phi2);

            h_deltaphi->Fill(delta_phi); 
            h_acoplanarity->Fill(acoplanarity);

            h_invmass->Fill(invmass);

            h_ptsum->Fill(pt_2y);
            
            if (p1.E() > p2.E()){
           
            h_ptmore->Fill(pt1);
            h_etamore->Fill(eta1);
            h_phimore->Fill(phi1);
            h_ptless->Fill(pt2);
            h_etaless->Fill(eta2);
            h_philess->Fill(phi2);

            }
            else if(p2.E() > p1.E()){
            
            h_ptmore->Fill(pt2);
            h_etamore->Fill(eta2);
            h_phimore->Fill(phi2);
            h_ptless->Fill(pt1);
            h_etaless->Fill(eta1);
            h_philess->Fill(phi1);
            }
            
            h_sc_asymmetry->Fill(scalar_asymmetry);
            h_vec_asymmetry->Fill(vector_asymmetry);

            h_PtvsM->Fill(invmass, pt_2y);
            h_AsvsM->Fill(invmass, scalar_asymmetry);
            h_AvvsM->Fill(invmass, vector_asymmetry);
            h_AcovsM->Fill(invmass, acoplanarity);

			
    // Both particles p_T > 1 GeV
    if (p1.Pt() > 1 and p2.Pt() > 1){
            
            h_cutflow->Fill(3);
            
            h_pt1->Fill(pt1);
            h_pt1->Fill(pt2);
            h_eta1->Fill(eta1);
            h_eta1->Fill(eta2);
            h_phi1->Fill(phi1);
            h_phi1->Fill(phi2);
            h_rapidity1->Fill(rapidity1);
            h_rapidity1->Fill(rapidity2);
            h_acoplanarity1->Fill(acoplanarity);
            h_invmass1->Fill(invmass);
            h_deltaphi1->Fill(delta_phi);
            h_ptsum1->Fill(pt_sum.Mod());
            h_sc_asymmetry1->Fill(scalar_asymmetry);
            h_vec_asymmetry1->Fill(vector_asymmetry);    
    }

    // Both particles p_T > 2 GeV
    if (p1.Pt() > 2 and p2.Pt() >2){
            
            h_cutflow->Fill(4);
            
            h_pt2->Fill(pt1);
            h_pt2->Fill(pt2);
            h_eta2->Fill(eta1);
            h_eta2->Fill(eta2);
            h_phi2->Fill(phi1);
            h_phi2->Fill(phi2);
            h_rapidity2->Fill(rapidity1);
            h_rapidity2->Fill(rapidity2);
            h_acoplanarity2->Fill(acoplanarity);
            h_invmass2->Fill(invmass);
            h_deltaphi2->Fill(delta_phi);
            h_ptsum2->Fill(pt_sum.Mod());
            h_sc_asymmetry2->Fill(scalar_asymmetry);
            h_vec_asymmetry2->Fill(vector_asymmetry);    
        }

            
        //}
        particles_indexes.clear();
    }
}
    

    std::cout << "Saving histograms ..." << std::endl;


    //////// ======== HISTOGRAMS SAVING TO NEW .ROOT FILE ======== /////////
    
    TString full_path = directory + output_filename;
    
    TFile *newfile = new TFile(full_path, "RECREATE");

    newfile->cd();

    TDirectory *maindir = newfile->mkdir("Entries_without_showering");
    maindir->cd();
    
    h_cutflow->Write();
    
    TDirectory *dir1 = maindir->mkdir("Without_Cut"); // all entries
    dir1->cd();

    h_pt->Write();
    h_eta->Write();
    h_phi->Write();
    h_rapidity->Write();
    h_eventsize->Write();
    h_acoplanarity->Write();
    h_invmass->Write();
    h_deltaphi->Write();
    h_ptsum->Write();
    
    h_ptmore->Write();
    h_etamore->Write();
    h_phimore->Write();
    h_ptless->Write();
    h_etaless->Write();
    h_philess->Write();

    h_sc_asymmetry->Write();
    h_vec_asymmetry->Write();

    h_PtvsM->Write();
    h_AsvsM->Write();
    h_AvvsM->Write();
    h_AcovsM->Write();
	
    newfile->cd();
    maindir->cd();
    
    TDirectory *dir2 = maindir->mkdir("First_Cut"); // p_T > 1 GeV
    dir2->cd();
    
    h_pt1->Write();
    h_eta1->Write();
    h_phi1->Write();
    h_rapidity1->Write();
    h_acoplanarity1->Write();
    h_invmass1->Write();
    h_deltaphi1->Write();
    h_ptsum1->Write();
    h_sc_asymmetry1->Write();
    h_vec_asymmetry1->Write();

    newfile->cd();
    maindir->cd();
    
    TDirectory *dir3 = maindir->mkdir("Second_Cut"); // p_T > 2 GeV
    dir3->cd();

    h_pt2->Write();
    h_eta2->Write();
    h_phi2->Write();
    h_rapidity2->Write();
    h_acoplanarity2->Write();
    h_invmass2->Write();
    h_deltaphi2->Write();
    h_ptsum2->Write();
    h_sc_asymmetry2->Write();
    h_vec_asymmetry2->Write();


    newfile->Close(); 

    cout << "Done." << endl;

}
