#include "Hospital.h"

#include <cassert>

std::ostream& operator<<(std::ostream& s, const EventResult& r)
{
    int enumIndex = (r.type < 0 || r.type > InvalidEvent) ? InvalidEvent : r.type;
    s << "Time[" << r.timePoint << "]: ";
    switch(enumIndex)
    {
        case DoctorQueueCheck:
            s << "Doctor(" << r.patientIdOrDoctorIndex
              << ") checked the patient queue." << std::endl;
            break;
        case RegistrationQueueEntrance:
            s << "Patient(" << r.patientIdOrDoctorIndex
              << ") " << "is registering." << std::endl;
            break;
        case RegistrationEnd:
            s << "Patient(" << r.patientIdOrDoctorIndex
              << ") registeration is complete." << std::endl;
            break;
        case ExaminationEnd:
            s << "Patient(" << r.patientIdOrDoctorIndex
              << ") examination is completed." << std::endl;
            break;
        case InvalidEvent:
        default:
            s << "Invalid Event!" << std::endl;
            break;
    }

    return s;
}

int Doctor::ExamTimeOf(const Patient& patient) const
{
    int patientPriority = patient.getPriority();
    int maxPriority = MAX_PATIENT_PRIORTIY;
    int doctorsBaseTime = baselineExaminationTime;
    return (maxPriority - patientPriority + 1) * doctorsBaseTime;
}


Hospital::Hospital(const Doctor& d0,
                   const Doctor& d1,
                   int rTime, int docTime)
    : currentTime(0)
    , registrationTime(rTime)
    , doctorCheckTime(docTime)
{
    doctors[0] = d0;
    doctors[1] = d1;
    patientsInExam[0] = NULL;
    patientsInExam[1] = NULL;

    eventQueue.InsertItem(new Event(currentTime + doctorCheckTime, DoctorQueueCheck, 0));
    eventQueue.InsertItem(new Event(currentTime + doctorCheckTime, DoctorQueueCheck, 1));
}

Hospital::~Hospital()
{
    while (!regQueue.IsEmpty()) { // Delete all patients in the regQueue
        Patient* patient = regQueue.Dequeue();
        delete patient;
    }

    
    // Delete patients in examination?
    for (int i = 0; i < 2; i++) {
        if (patientsInExam[i] != NULL) {
            delete patientsInExam[i];
            patientsInExam[i] = NULL;
        }
    }
    

    
    while (!examQueue.IsEmpty()) {
        Patient* patient = examQueue.RemoveFirstItem();
        delete patient;
    }

    while (!eventQueue.IsEmpty()) {
        Event* event = eventQueue.RemoveFirstItem();
        delete event;
    }
    
}

void Hospital::AddPatient(int id, int priority)
{
    // create a new patient with id and priority
    Patient* new_patient = new Patient(id, priority);
    
    // Add to registration queue immediately
    regQueue.Enqueue(new_patient);

    // A RegistrationQueueEntrance event will be added to the system.
    eventQueue.InsertItem(new Event(currentTime, RegistrationQueueEntrance, new_patient));

}

EventResult Hospital::DoSingleEventIteration()
{
    EventResult result;
    
    // Check if eventQueue is empty
    if (eventQueue.IsEmpty()) {
        result.type = InvalidEvent;
        result.patientIdOrDoctorIndex = -1;
        result.timePoint = currentTime;
        return result;
    }
    
    // A single item will be removed from the event list, and processed according to Section 3.2.
    Event* event = eventQueue.RemoveFirstItem();
    EventType eventType = event->getType(); // Get the type of the event -> it is an enum

    // Get the time of the event and update the current time
    currentTime = event->getTimePoint(); 

    // for the result to be returned
    result.timePoint = currentTime;
    result.type = eventType;

    switch (eventType)
    {
    case RegistrationQueueEntrance: {  
        Patient* patient = const_cast<Patient*>(event->getPatient());

        // Add patient to regQueue when processing this event
        // regQueue.Enqueue(patient);
        eventQueue.InsertItem(new Event(currentTime + registrationTime, RegistrationEnd, event->getPatient()));
        result.patientIdOrDoctorIndex = event->getPatient()->getId();
        break;                       
    }
    case RegistrationEnd: { // the patient will be removed from regQueue and added to the examQueue.
        if(regQueue.IsEmpty()) {
            result.type = InvalidEvent;
            result.patientIdOrDoctorIndex = -1;
            break;
        }

        Patient* patient = regQueue.Dequeue();
        examQueue.InsertItem(patient);
        result.patientIdOrDoctorIndex = patient->getId();
        break;
    }
    case DoctorQueueCheck: {
        int doctorIndex = event->getDoctorIndex();

        if(!examQueue.IsEmpty() && patientsInExam[doctorIndex] == NULL) { // if examQueue is not empty
            Patient* patient = examQueue.RemoveFirstItem();
            Doctor& doctor = doctors[doctorIndex];
            patientsInExam[doctorIndex] = patient;
            eventQueue.InsertItem(new Event(currentTime + doctor.ExamTimeOf(*patient), ExaminationEnd, patient));
        } else {
            eventQueue.InsertItem(new Event(currentTime + doctorCheckTime, DoctorQueueCheck, doctorIndex));
        }
        result.patientIdOrDoctorIndex = doctorIndex;
        break;
    }
    case ExaminationEnd: {
        const Patient* patient = event->getPatient();
        int patientId = patient->getId();
        
        // Find which doctor was examining this patient
        int doctorIndex = -1;
        for(int i = 0; i < 2; i++) {
            if(patientsInExam[i] == patient) {
                doctorIndex = i;
                break;
            }
        }

        if(doctorIndex != -1) {
            patientsInExam[doctorIndex] = NULL;
            delete event->getPatient();

            if(!examQueue.IsEmpty()) {
                Patient* next_patient = examQueue.RemoveFirstItem();
                Doctor& doctor = doctors[doctorIndex];
                patientsInExam[doctorIndex] = next_patient;
                eventQueue.InsertItem(new Event(currentTime + doctor.ExamTimeOf(*next_patient), ExaminationEnd, next_patient));
            } else {
                eventQueue.InsertItem(new Event(currentTime + doctorCheckTime, DoctorQueueCheck, doctorIndex));
            }
            result.patientIdOrDoctorIndex = patientId;
        }
        break;
    }
    default: {
        result.type = InvalidEvent;
        result.patientIdOrDoctorIndex = -1;
        break;
    }
    }

    delete event;
    return result;
}
